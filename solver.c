/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;
    uint32_t i = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;
    
    int plc, E; //policy;
    
    int full = 0;
    cache_flush();
    cache_load(0);
    for (i = 1; i < 13; i++) {
        cache_load(i << 28);
	for (uint32_t j = 0; j <= i; j++) {
	    if (!cache_load(j << 28)) full = 1;
	}
	
	if (full) {
	    E = i;
	    break; 
	}
    }    
    if (!full) {
        E = 16;
    }

    int s = -1;

    for (int cadi = 1; cadi <= 9; cadi++) {
        int shift = b + cadi;
        int conflict = 0;
        cache_flush();

    	for (uint32_t k = 0; k <= (uint32_t)E; k++) {
	    cache_load(k << shift);
    	}

    	for (uint32_t k = 0; k <= (uint32_t)E; k++) {
            if (!cache_load(k << shift)) {
                conflict = 1;
                break;
            }
        }

        if (conflict) {
            s = cadi;
            break;
    	}
    }

    //计算write_allocate.
    int w_allo = 1;
    cache_flush();

    cache_store(0);
    if (cache_store(0)) {
	w_allo = 1;
    }
    else {
        w_allo = 0;
    }



    if (E == 1) {
        plc = POLICY_LRU;
	report(b, s, E, plc, w_allo);	
	return;
    }
    
    cache_flush();
    int lru, fifo;
    lru = 1;
    fifo = 1;
    for (i = 0; i < 100; i++) {
	cache_flush();    
        for (uint32_t k = 0; k < 2;k++) {
	    cache_load(k << 28);
	    //cache_load(k << 28);并且顺便访问一次。
	}
	cache_load(0); //这个时候肯定没有满，先访问0，使得0最先入队，但是LRU是1<<28对应的块，从而区分开了。
	
	for (uint32_t k = 2; k < E; k++) {
	    cache_load(k << 28);
	}

	//加载一块标记和前面的都不同的，踢出一个。
	cache_load(1 << 27);
	if (cache_load(0)) fifo = 0;
	//这样如果是lru,那么1 << 28对应的块是被踢掉的。
	//如果说fifo，0应该是第一个被踢掉的。
	//加载新块，踢掉某一个。
	if (cache_load(1 << 28)) lru = 0;
	
	
    }    

    if (fifo) plc = POLICY_FIFO;
    if (lru && !fifo) plc = POLICY_LRU;
    if (!fifo && !lru) plc = POLICY_RANDOM;
    
    report(b, s, E, plc, w_allo);


}
