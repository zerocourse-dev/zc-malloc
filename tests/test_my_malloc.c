#include "test_framework.h"
#include "my_malloc.h"
#include <stdint.h>
#include <string.h>

/* ---------------------------------------------------------------
 * Helper: check 16-byte alignment
 * --------------------------------------------------------------- */
static int is_aligned(void *ptr) {
    return ((uintptr_t)ptr % 16) == 0;
}

/* ---------------------------------------------------------------
 * Basic malloc tests
 * --------------------------------------------------------------- */

TEST(malloc, basic_allocation) {
    my_heap_reset();
    void *p = my_malloc(32);
    ASSERT_NOT_NULL(p);
}

TEST(malloc, returns_aligned_pointer) {
    my_heap_reset();
    void *p = my_malloc(1);
    ASSERT_NOT_NULL(p);
    ASSERT_TRUE(is_aligned(p));
}

TEST(malloc, zero_size_returns_null) {
    my_heap_reset();
    void *p = my_malloc(0);
    ASSERT_NULL(p);
}

TEST(malloc, multiple_allocations_different_addresses) {
    my_heap_reset();
    void *a = my_malloc(32);
    void *b = my_malloc(32);
    void *c = my_malloc(32);
    ASSERT_NOT_NULL(a);
    ASSERT_NOT_NULL(b);
    ASSERT_NOT_NULL(c);
    ASSERT_TRUE(a != b);
    ASSERT_TRUE(b != c);
    ASSERT_TRUE(a != c);
}

TEST(malloc, no_overlap) {
    my_heap_reset();
    char *a = (char *)my_malloc(64);
    char *b = (char *)my_malloc(64);
    ASSERT_NOT_NULL(a);
    ASSERT_NOT_NULL(b);
    /* Blocks should not overlap: one must start at least 64 bytes after the other */
    ptrdiff_t diff = b > a ? b - a : a - b;
    ASSERT_TRUE(diff >= 64);
}

TEST(malloc, write_and_read) {
    my_heap_reset();
    unsigned char *p = (unsigned char *)my_malloc(128);
    ASSERT_NOT_NULL(p);
    for (int i = 0; i < 128; i++) {
        p[i] = (unsigned char)(i & 0xFF);
    }
    for (int i = 0; i < 128; i++) {
        ASSERT_EQ((unsigned char)(i & 0xFF), p[i]);
    }
}

TEST(malloc, large_allocation) {
    my_heap_reset();
    void *p = my_malloc(4096);
    ASSERT_NOT_NULL(p);
    ASSERT_TRUE(is_aligned(p));
}

TEST(malloc, many_small_allocations) {
    my_heap_reset();
    void *ptrs[100];
    for (int i = 0; i < 100; i++) {
        ptrs[i] = my_malloc(8);
        ASSERT_NOT_NULL(ptrs[i]);
        ASSERT_TRUE(is_aligned(ptrs[i]));
    }
    /* All addresses unique */
    for (int i = 0; i < 100; i++) {
        for (int j = i + 1; j < 100; j++) {
            ASSERT_TRUE(ptrs[i] != ptrs[j]);
        }
    }
}

TEST(malloc, alignment_various_sizes) {
    my_heap_reset();
    size_t sizes[] = {1, 3, 7, 13, 17, 31, 33, 63, 65, 100, 255, 1024};
    for (int i = 0; i < 12; i++) {
        void *p = my_malloc(sizes[i]);
        ASSERT_NOT_NULL(p);
        ASSERT_TRUE(is_aligned(p));
    }
}

/* ---------------------------------------------------------------
 * Free tests
 * --------------------------------------------------------------- */

TEST(free, free_and_reuse) {
    my_heap_reset();
    void *a = my_malloc(32);
    ASSERT_NOT_NULL(a);
    my_free(a);
    void *b = my_malloc(32);
    ASSERT_NOT_NULL(b);
    /* Should reuse the freed block — same address */
    ASSERT_TRUE(a == b);
}

TEST(free, free_order_independence) {
    my_heap_reset();
    void *a = my_malloc(32);
    void *b = my_malloc(32);
    void *c = my_malloc(32);
    ASSERT_NOT_NULL(a);
    ASSERT_NOT_NULL(b);
    ASSERT_NOT_NULL(c);
    /* Free in different order — no crash */
    my_free(b);
    my_free(a);
    my_free(c);
}

TEST(free, free_null_is_noop) {
    my_heap_reset();
    /* Should not crash */
    my_free(NULL);
}

/* ---------------------------------------------------------------
 * Coalescing tests
 * --------------------------------------------------------------- */

TEST(coalesce, adjacent_blocks_merge) {
    my_heap_reset();
    void *a = my_malloc(32);
    void *b = my_malloc(32);
    ASSERT_NOT_NULL(a);
    ASSERT_NOT_NULL(b);
    my_free(a);
    my_free(b);
    HeapStats stats;
    my_heap_stats(&stats);
    /* After coalescing, should be 1 free block, not 2 */
    ASSERT_EQ(1, (long long)stats.num_free_blocks);
}

TEST(coalesce, three_blocks_merge) {
    my_heap_reset();
    void *a = my_malloc(32);
    void *b = my_malloc(32);
    void *c = my_malloc(32);
    ASSERT_NOT_NULL(a);
    ASSERT_NOT_NULL(b);
    ASSERT_NOT_NULL(c);
    /* Free outer blocks first, then middle — all should coalesce */
    my_free(a);
    my_free(c);
    my_free(b);
    HeapStats stats;
    my_heap_stats(&stats);
    ASSERT_EQ(1, (long long)stats.num_free_blocks);
}

TEST(coalesce, coalesced_block_is_reusable) {
    my_heap_reset();
    void *a = my_malloc(32);
    void *b = my_malloc(32);
    ASSERT_NOT_NULL(a);
    ASSERT_NOT_NULL(b);
    my_free(a);
    my_free(b);
    /* Coalesced block should be large enough for a bigger allocation */
    void *c = my_malloc(64);
    ASSERT_NOT_NULL(c);
    /* Should reuse coalesced space (address at or near start) */
    ASSERT_TRUE((char *)c <= (char *)b);
}

/* ---------------------------------------------------------------
 * Realloc tests
 * --------------------------------------------------------------- */

TEST(realloc, null_ptr_acts_as_malloc) {
    my_heap_reset();
    void *p = my_realloc(NULL, 64);
    ASSERT_NOT_NULL(p);
    ASSERT_TRUE(is_aligned(p));
}

TEST(realloc, zero_size_acts_as_free) {
    my_heap_reset();
    void *p = my_malloc(64);
    ASSERT_NOT_NULL(p);
    void *q = my_realloc(p, 0);
    ASSERT_NULL(q);
}

TEST(realloc, grow_preserves_data) {
    my_heap_reset();
    unsigned char *p = (unsigned char *)my_malloc(32);
    ASSERT_NOT_NULL(p);
    for (int i = 0; i < 32; i++) {
        p[i] = (unsigned char)i;
    }
    unsigned char *q = (unsigned char *)my_realloc(p, 128);
    ASSERT_NOT_NULL(q);
    for (int i = 0; i < 32; i++) {
        ASSERT_EQ(i, q[i]);
    }
}

TEST(realloc, shrink_preserves_data) {
    my_heap_reset();
    unsigned char *p = (unsigned char *)my_malloc(128);
    ASSERT_NOT_NULL(p);
    for (int i = 0; i < 64; i++) {
        p[i] = (unsigned char)(i + 100);
    }
    unsigned char *q = (unsigned char *)my_realloc(p, 64);
    ASSERT_NOT_NULL(q);
    for (int i = 0; i < 64; i++) {
        ASSERT_EQ((unsigned char)(i + 100), q[i]);
    }
}

TEST(realloc, preserves_100_bytes) {
    my_heap_reset();
    unsigned char *p = (unsigned char *)my_malloc(100);
    ASSERT_NOT_NULL(p);
    for (int i = 0; i < 100; i++) {
        p[i] = (unsigned char)(i * 3);
    }
    unsigned char *q = (unsigned char *)my_realloc(p, 200);
    ASSERT_NOT_NULL(q);
    ASSERT_TRUE(is_aligned(q));
    for (int i = 0; i < 100; i++) {
        ASSERT_EQ((unsigned char)(i * 3), q[i]);
    }
}

/* ---------------------------------------------------------------
 * Calloc tests
 * --------------------------------------------------------------- */

TEST(calloc, returns_zeroed_memory) {
    my_heap_reset();
    unsigned char *p = (unsigned char *)my_calloc(1, 64);
    ASSERT_NOT_NULL(p);
    for (int i = 0; i < 64; i++) {
        ASSERT_EQ(0, p[i]);
    }
}

TEST(calloc, multiple_elements) {
    my_heap_reset();
    int *p = (int *)my_calloc(10, sizeof(int));
    ASSERT_NOT_NULL(p);
    for (int i = 0; i < 10; i++) {
        ASSERT_EQ(0, p[i]);
    }
}

TEST(calloc, aligned) {
    my_heap_reset();
    void *p = my_calloc(5, 100);
    ASSERT_NOT_NULL(p);
    ASSERT_TRUE(is_aligned(p));
}

/* ---------------------------------------------------------------
 * Heap stats tests
 * --------------------------------------------------------------- */

TEST(stats, after_malloc) {
    my_heap_reset();
    my_malloc(32);
    HeapStats stats;
    my_heap_stats(&stats);
    ASSERT_EQ(1, (long long)stats.num_alloc_blocks);
    ASSERT_TRUE(stats.total_allocated >= 32);
    ASSERT_TRUE(stats.heap_size > 0);
}

TEST(stats, after_free) {
    my_heap_reset();
    void *p = my_malloc(32);
    my_free(p);
    HeapStats stats;
    my_heap_stats(&stats);
    ASSERT_EQ(0, (long long)stats.num_alloc_blocks);
    ASSERT_EQ(1, (long long)stats.num_free_blocks);
    ASSERT_TRUE(stats.total_free >= 32);
}

TEST(stats, multiple_allocs) {
    my_heap_reset();
    my_malloc(32);
    my_malloc(64);
    my_malloc(16);
    HeapStats stats;
    my_heap_stats(&stats);
    ASSERT_EQ(3, (long long)stats.num_alloc_blocks);
    ASSERT_TRUE(stats.total_allocated >= 112);
}

TEST(stats, coalesced_count) {
    my_heap_reset();
    void *a = my_malloc(32);
    void *b = my_malloc(32);
    void *c = my_malloc(32);
    (void)c; /* keep c allocated */
    my_free(a);
    my_free(b);
    HeapStats stats;
    my_heap_stats(&stats);
    /* a and b coalesced into 1 free block, c still allocated */
    ASSERT_EQ(1, (long long)stats.num_free_blocks);
    ASSERT_EQ(1, (long long)stats.num_alloc_blocks);
}

TEST(stats, empty_heap) {
    my_heap_reset();
    HeapStats stats;
    my_heap_stats(&stats);
    ASSERT_EQ(0, (long long)stats.num_alloc_blocks);
    ASSERT_EQ(0, (long long)stats.num_free_blocks);
    ASSERT_EQ(0, (long long)stats.total_allocated);
    ASSERT_EQ(0, (long long)stats.total_free);
}

/* ---------------------------------------------------------------
 * Stress tests
 * --------------------------------------------------------------- */

TEST(stress, malloc_free_cycles) {
    my_heap_reset();
    for (int i = 0; i < 50; i++) {
        size_t sz = (size_t)((i + 1) * 8);
        void *p = my_malloc(sz);
        ASSERT_NOT_NULL(p);
        ASSERT_TRUE(is_aligned(p));
        /* Write to verify usability */
        memset(p, 0xAB, sz);
        my_free(p);
    }
}

TEST(stress, interleaved_alloc_free) {
    my_heap_reset();
    void *ptrs[20];
    /* Allocate 20 blocks */
    for (int i = 0; i < 20; i++) {
        ptrs[i] = my_malloc(16 + i * 8);
        ASSERT_NOT_NULL(ptrs[i]);
    }
    /* Free every other one */
    for (int i = 0; i < 20; i += 2) {
        my_free(ptrs[i]);
    }
    /* Allocate into the freed slots */
    for (int i = 0; i < 20; i += 2) {
        ptrs[i] = my_malloc(16 + i * 8);
        ASSERT_NOT_NULL(ptrs[i]);
    }
    /* Free all */
    for (int i = 0; i < 20; i++) {
        my_free(ptrs[i]);
    }
    HeapStats stats;
    my_heap_stats(&stats);
    ASSERT_EQ(0, (long long)stats.num_alloc_blocks);
}

TEST(stress, realloc_growth_pattern) {
    my_heap_reset();
    unsigned char *p = (unsigned char *)my_malloc(8);
    ASSERT_NOT_NULL(p);
    p[0] = 0xDE;
    for (int i = 1; i <= 10; i++) {
        size_t new_sz = (size_t)(8 * (i + 1));
        p = (unsigned char *)my_realloc(p, new_sz);
        ASSERT_NOT_NULL(p);
        ASSERT_EQ(0xDE, p[0]);
    }
    my_free(p);
}

/* ---------------------------------------------------------------
 * main
 * --------------------------------------------------------------- */

int main(void) {
    RUN_ALL_TESTS();
}
