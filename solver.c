/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"
static int all_hit(int n, uint32_t stride)
{
    cache_flush();

    for (int i = 0; i < n; i++)
        cache_load(i * stride);

    for (int i = 0; i < n; i++) {
        if (!cache_load(i * stride))
            return 0;
    }

    return 1;
}

// 单次替换策略探测
static int policy_probe(int E, uint32_t stride, int target)
{
    cache_flush();

    for (int i = 0; i < E; i++)
        cache_load(i * stride);

    cache_load(0);
    cache_load(E * stride);

    return cache_load(target * stride);
}

// 判断替换策略
static int find_policy(int E, uint32_t stride)
{
    if (E == 1)
        return POLICY_LRU;

    int possible_lru = 1;
    int possible_fifo = 1;

    for (int i = 0; i < 128; i++) {
        int a = policy_probe(E, stride, 0);
        int b = policy_probe(E, stride, 1);

        if (a != 1 || b != 0)
            possible_lru = 0;

        if (a != 0 || b != 1)
            possible_fifo = 0;

        if (!possible_lru && !possible_fifo)
            return POLICY_RANDOM;
    }

    if (possible_lru)
        return POLICY_LRU;

    if (possible_fifo)
        return POLICY_FIFO;

    return POLICY_RANDOM;
}

void solve(void)
{
    int b = 0;
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    uint32_t stride = 1u << (b + 9);
    int E = 1;
    while (all_hit(E + 1, stride))
        E++;

    int s = 0;

    while (all_hit(E + 1, 1u << (b + s)))
        s++;
    stride = 1u << (b + s);

    cache_flush();
    cache_store(0);

    int write_allocate = cache_load(0);
    int policy = find_policy(E, stride);

    report(b, s, E, policy, write_allocate);
}
