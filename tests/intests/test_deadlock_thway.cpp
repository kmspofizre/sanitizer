#include <pthread.h>

pthread_mutex_t m1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t m2 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t m3 = PTHREAD_MUTEX_INITIALIZER;

void* run1(void*) {
    pthread_mutex_lock(&m1);
    pthread_mutex_lock(&m2);
    pthread_mutex_unlock(&m2);
    pthread_mutex_unlock(&m1);
    return nullptr;
}

void* run2(void*) {
    pthread_mutex_lock(&m2);
    pthread_mutex_lock(&m3);
    pthread_mutex_unlock(&m3);
    pthread_mutex_unlock(&m2);
    return nullptr;
}

void* run3(void*) {
    pthread_mutex_lock(&m3);
    pthread_mutex_lock(&m1);
    pthread_mutex_unlock(&m1);
    pthread_mutex_unlock(&m3);
    return nullptr;
}

int main() {
    pthread_t t1, t2, t3;
    pthread_create(&t1, nullptr, run1, nullptr);
    pthread_join(t1, nullptr);

    pthread_create(&t2, nullptr, run2, nullptr);
    pthread_join(t2, nullptr);

    pthread_create(&t3, nullptr, run3, nullptr);
    pthread_join(t3, nullptr);
    return 0;
}