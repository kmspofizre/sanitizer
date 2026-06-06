#include <pthread.h>
#include <stdio.h>

pthread_mutex_t m1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t m2 = PTHREAD_MUTEX_INITIALIZER;

void* run(void*) {
    pthread_mutex_lock(&m1);
    pthread_mutex_lock(&m2);
    pthread_mutex_unlock(&m2);
    pthread_mutex_unlock(&m1);
    return nullptr;
}

int main() {
    pthread_t t1, t2;
    pthread_create(&t1, nullptr, run, nullptr);
    pthread_create(&t2, nullptr, run, nullptr);
    pthread_join(t1, nullptr);
    pthread_join(t2, nullptr);
    printf("OK: Finished without problems.\n");
    return 0;
}