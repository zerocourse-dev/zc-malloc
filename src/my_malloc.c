#include "my_malloc.h"
#include <unistd.h>
#include <string.h>

/* ---------------------------------------------------------------
 * Internal state
 * --------------------------------------------------------------- */
static void *heap_start = NULL;

/* ---------------------------------------------------------------
 * my_heap_reset — Reset the heap for testing isolation.
 * PROVIDED — do not modify.
 * --------------------------------------------------------------- */
void my_heap_reset(void) {
    if (heap_start != NULL) {
        brk(heap_start);
    }
    heap_start = sbrk(0);
    /* TODO: Reset any internal state (free list head, etc.) */
}

/* ---------------------------------------------------------------
 * my_malloc — Allocate at least `size` bytes.
 *
 * Returns a pointer to usable memory (after the block header),
 * aligned to 16 bytes. Returns NULL if size is 0.
 *
 * TODO: Implement using sbrk() to grow the heap, block headers
 * with size + allocated bit, and a free list for reuse.
 * --------------------------------------------------------------- */
void *my_malloc(size_t size) {
    (void)size;
    /* TODO: Implement my_malloc */
    return NULL;
}

/* ---------------------------------------------------------------
 * my_free — Free a previously allocated block.
 *
 * Adds the block back to the free list and coalesces with
 * adjacent free blocks using boundary tags.
 *
 * TODO: Implement block freeing with coalescing.
 * --------------------------------------------------------------- */
void my_free(void *ptr) {
    (void)ptr;
    /* TODO: Implement my_free */
}

/* ---------------------------------------------------------------
 * my_realloc — Resize an allocation, preserving existing data.
 *
 * - If ptr is NULL, acts as my_malloc(new_size).
 * - If new_size is 0 and ptr is non-NULL, acts as my_free(ptr).
 * - Otherwise, allocates new block, copies data, frees old block.
 *
 * TODO: Implement realloc.
 * --------------------------------------------------------------- */
void *my_realloc(void *ptr, size_t new_size) {
    (void)ptr;
    (void)new_size;
    /* TODO: Implement my_realloc */
    return NULL;
}

/* ---------------------------------------------------------------
 * my_calloc — Allocate zeroed memory for count * size bytes.
 *
 * TODO: Implement using my_malloc + memset.
 * --------------------------------------------------------------- */
void *my_calloc(size_t count, size_t size) {
    (void)count;
    (void)size;
    /* TODO: Implement my_calloc */
    return NULL;
}

/* ---------------------------------------------------------------
 * my_heap_stats — Fill a HeapStats struct with current heap info.
 *
 * Walk the heap from heap_start to the current break, counting
 * allocated and free blocks and their payload sizes.
 *
 * TODO: Implement heap traversal and statistics.
 * --------------------------------------------------------------- */
void my_heap_stats(HeapStats *stats) {
    if (stats == NULL) return;
    memset(stats, 0, sizeof(HeapStats));
    /* TODO: Implement my_heap_stats */
}
