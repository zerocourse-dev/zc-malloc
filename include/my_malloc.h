#ifndef MY_MALLOC_H
#define MY_MALLOC_H

#include <stddef.h>

// Public API
void *my_malloc(size_t size);
void  my_free(void *ptr);
void *my_realloc(void *ptr, size_t new_size);
void *my_calloc(size_t count, size_t size);

// Heap statistics
typedef struct {
    size_t total_allocated;   // Total bytes in allocated blocks (payload only)
    size_t total_free;        // Total bytes in free blocks (payload only)
    size_t num_free_blocks;   // Number of free blocks
    size_t num_alloc_blocks;  // Number of allocated blocks
    size_t heap_size;         // Total heap size from sbrk
} HeapStats;

void my_heap_stats(HeapStats *stats);

// Reset heap state (for testing — calls brk to reset)
void my_heap_reset(void);

#endif
