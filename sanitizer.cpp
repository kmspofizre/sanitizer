#define _GNU_SOURCE
#include "sanitizer.h"
#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

typedef int (*mutex_fn)(pthread_mutex_t*);
static mutex_fn real_lock = nullptr;
static mutex_fn real_unlock = nullptr;

static pthread_mutex_t internal_mutex = PTHREAD_MUTEX_INITIALIZER;
static thread_local bool inside_hook = false;
static thread_local std::vector<void*> current_held;

static std::unordered_map<void*, std::vector<Edge>> graph;

static void init_syms() {
    if (!real_lock) {
        real_lock = (mutex_fn)dlsym(RTLD_NEXT, "pthread_mutex_lock");
    }
    if (!real_unlock) {
        real_unlock = (mutex_fn)dlsym(RTLD_NEXT, "pthread_mutex_unlock");
    }
}

void clear_state() {
    graph.clear();
    current_held.clear();
}

const std::unordered_map<void*, std::vector<Edge>>& get_graph() {
    return graph;
}

static bool dfs(void* curr, void* target, std::unordered_set<void*>& visited, std::vector<void*>& path) {
    if (curr == target) {
        path.push_back(curr);
        return true;
    }
    visited.insert(curr);
    path.push_back(curr);

    if (graph.count(curr)) {
        for (const auto& edge : graph[curr]) {
            if (visited.find(edge.to) == visited.end()) {
                if (dfs(edge.to, target, visited, path)) {
                    return true;
                }
            }
        }
    }
    path.pop_back();
    return false;
}

bool add_edge_and_check_cycle(void* from, void* to, pthread_t thread) {
    if (graph.count(from)) {
        for (const auto& edge : graph[from]) {
            if (edge.to == to) return false; 
        }
    }

    std::unordered_set<void*> visited;
    std::vector<void*> path;
    bool has_cycle = false;

    if (dfs(to, from, visited, path)) {
        has_cycle = true;
        fprintf(stderr, "\n Potential deadlock detected\n");
        fprintf(stderr, "Cycle: ");
        for (size_t i = 0; i < path.size(); ++i) {
            fprintf(stderr, "%p -> ", path[i]);
        }
        fprintf(stderr, "%p\n", to);
        fprintf(stderr, "Thread %lu requested %p while holding %p\n\n", (unsigned long)thread, to, from);
    }

    graph[from].push_back({to, thread});
    return has_cycle;
}

extern "C" int pthread_mutex_lock(pthread_mutex_t* mutex) {
    init_syms();

    if (inside_hook) {
        return real_lock(mutex);
    }

    inside_hook = true;
    real_lock(&internal_mutex);

    for (void* held : current_held) {
        if (held != (void*)mutex) {
            add_edge_and_check_cycle(held, (void*)mutex, pthread_self());
        }
    }

    real_unlock(&internal_mutex);
    inside_hook = false;

    int rc = real_lock(mutex);

    if (rc == 0) {
        inside_hook = true;
        real_lock(&internal_mutex);
        if (std::find(current_held.begin(), current_held.end(), (void*)mutex) == current_held.end()) {
            current_held.push_back((void*)mutex);
        }
        real_unlock(&internal_mutex);
        inside_hook = false;
    }

    return rc;
}

extern "C" int pthread_mutex_unlock(pthread_mutex_t* mutex) {
    init_syms();

    if (inside_hook) {
        return real_unlock(mutex);
    }

    inside_hook = true;
    real_lock(&internal_mutex);

    auto it = std::find(current_held.begin(), current_held.end(), (void*)mutex);
    if (it != current_held.end()) {
        current_held.erase(it);
    }

    real_unlock(&internal_mutex);
    inside_hook = false;

    return real_unlock(mutex);
}