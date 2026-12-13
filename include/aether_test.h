/* include/aether_test.h — Incremental Thread-Safe Unit & Stress Harness (Day 1+) */
#ifndef AETHER_TEST_H
#define AETHER_TEST_H

#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif

#include "stdinclude.h"

static atomic_int g_aether_test_checks = 0;
static atomic_int g_aether_test_fails  = 0;

static inline uint64_t aether_now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

static inline void aether_sleep_ms(uint32_t ms) {
    struct timespec ts = {
        .tv_sec  = (time_t)(ms / 1000u),
        .tv_nsec = (long)(ms % 1000u) * 1000000L
    };
    nanosleep(&ts, NULL);
}

/* Fast per-thread deterministic PRNG (xorshift64*) for reproducible stress runs */
static inline uint64_t aether_prng_next(uint64_t *state) {
    uint64_t x = *state;
    x ^= x >> 12;
    x ^= x << 25;
    x ^= x >> 27;
    *state = x;
    return x * 2685821657736338717ULL;
}

#define AETHER_ASSERT(cond) do { \
    atomic_fetch_add_explicit(&g_aether_test_checks, 1, memory_order_relaxed); \
    if (!(cond)) { \
        atomic_fetch_add_explicit(&g_aether_test_fails, 1, memory_order_relaxed); \
        fprintf(stderr, "[FAIL] %s:%d: assertion failed: %s\n", FILE, LINE, #cond); \
        abort(); \
    } \
} while (0)

#define AETHER_ASSERT_EQ(a, b) do { \
    long long _va = (long long)(a); \
    long long _vb = (long long)(b); \
    atomic_fetch_add_explicit(&g_aether_test_checks, 1, memory_order_relaxed); \
    if (_va != _vb) { \
        atomic_fetch_add_explicit(&g_aether_test_fails, 1, memory_order_relaxed); \
        fprintf(stderr, "[FAIL] %s:%d: %s (%lld) != %s (%lld)\n", \
                FILE, LINE, #a, _va, #b, _vb); \
        abort(); \
    } \
} while (0)

#define AETHER_STRESS_REPORT(day_tag, total_ops, elapsed_ns) do { \
    double _ms = (double)(elapsed_ns) / 1e6; \
    double _mops = ((double)(total_ops) / ((double)(elapsed_ns) / 1e9)) / 1e6; \
    printf("[%s PASS] checks=%d | stress_ops=%llu | time=%.2f ms (%.2f M ops/s)\n", \
           (day_tag), atomic_load(&g_aether_test_checks), \
           (unsigned long long)(total_ops), _ms, _mops); \
} while (0)

#endif /* AETHER_TEST_H */
