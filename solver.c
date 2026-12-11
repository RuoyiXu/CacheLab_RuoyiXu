/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    int write_allocate, s, E, i, n;
    cache_flush();
    cache_store(0);
    write_allocate = cache_load(0);
    cache_flush();
    s = 1;
    for (i = 1; i <= 9; i++) {
        cache_flush();
        for (n = 0; n < (1 << i); n++)
            cache_load((uint32_t)n << (b + i));
        if (cache_load(0) == 0) { s = i - 1; break; }
        s = i;
    }
    if (s < 1) s = 1;
    E = 1;
    cache_flush();
    for (n = 0; n < 16; n++)
        cache_load((uint32_t)n << (b + s));
    for (i = 1; i <= 16; i++) {
        if (cache_load((uint32_t)(16 + i) << (b + s)) == 0) { E = i; break; }
        E = i + 1;
    }
    if (E > 16) E = 16;
    report(b, s, E, POLICY_LRU, write_allocate);
}
