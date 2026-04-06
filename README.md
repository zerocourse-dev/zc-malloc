# Dynamic Memory Allocator

A ZeroCourse project for Course 11.4: Performance Engineering of Software Systems (Week 13-16).

## What You'll Build

A custom `malloc`/`free`/`realloc` implementation in C using an implicit free list with boundary tag coalescing and 16-byte alignment. This is one of the classic systems programming projects — understanding how memory allocators work is essential for performance engineering.

| Function | Description |
|----------|-------------|
| `my_malloc(size)` | Allocate at least `size` bytes, return aligned pointer |
| `my_free(ptr)` | Free block, coalesce with adjacent free blocks |
| `my_realloc(ptr, size)` | Resize allocation preserving data |
| `my_calloc(count, size)` | Allocate zeroed memory |
| `my_heap_stats(stats)` | Report heap utilization statistics |

## Getting Started

1. Build and run tests: `make test` (all fail initially)
2. Open `src/my_malloc.c` and implement each function
3. Run `make test` again to check progress

## Tips

- Start with `my_malloc` — get basic allocation working first
- Use a block header that stores size + allocated bit (pack into low bit since blocks are aligned)
- For coalescing, use boundary tags (footer = copy of header) so you can walk backward
- `my_realloc` can be implemented using `my_malloc` + `memcpy` + `my_free` initially
- Use `sbrk()` to grow the heap when the free list is empty
- 16-byte alignment: round up all sizes to multiples of 16

## Running Tests

```
make test                    # Build and run all tests
make clean && make test      # Clean rebuild
```
