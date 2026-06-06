#ifndef SANITIZER_H
#define SANITIZER_H

#include <vector>
#include <unordered_map>
#include <pthread.h>

struct Edge {
    void* to;
    pthread_t thread;
};

void clear_state();
bool add_edge_and_check_cycle(void* from, void* to, pthread_t thread);
const std::unordered_map<void*, std::vector<Edge>>& get_graph();

#endif