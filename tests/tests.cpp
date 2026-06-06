#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "../sanitizer.h"

TEST_CASE("simple cycle detection") {
    clear_state();
    void* m1 = (void*)0x10;
    void* m2 = (void*)0x20;
    pthread_t t1 = pthread_self(); 

    CHECK(add_edge_and_check_cycle(m1, m2, t1) == false);
    CHECK(add_edge_and_check_cycle(m2, m1, t1) == true);
}

TEST_CASE("three-mutex cycle") {
    clear_state();
    void* m1 = (void*)0x10;
    void* m2 = (void*)0x20;
    void* m3 = (void*)0x30;
    pthread_t t1 = pthread_self(); 

    CHECK(add_edge_and_check_cycle(m1, m2, t1) == false);
    CHECK(add_edge_and_check_cycle(m2, m3, t1) == false);
    CHECK(add_edge_and_check_cycle(m3, m1, t1) == true);
}

TEST_CASE("no cycle in DAG") {
    clear_state();
    void* m1 = (void*)0x10;
    void* m2 = (void*)0x20;
    void* m3 = (void*)0x30;
    pthread_t t1 = pthread_self(); 

    CHECK(add_edge_and_check_cycle(m1, m2, t1) == false);
    CHECK(add_edge_and_check_cycle(m1, m3, t1) == false);
    CHECK(add_edge_and_check_cycle(m2, m3, t1) == false);
}