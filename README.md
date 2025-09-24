# Malloc, Calloc, Realloc & Free

Dynamic memory allocation and deallocation functions written in C.

### Usage

```c
#include "my_malloc"  // Include this header file

int* a = my_malloc(sizeof(int));  // Allocate space for 1 integer
int* b = my_calloc(5, sizeof(int)); // Allocate space for 5 integer and set them to zero
int* c = my_realloc(a, 10 * sizeof(int));  // Reallocate pointer a

// Free the space 
my_free(a);
my_free(b);
my_free(c);

```

### Implementation

For every block of space you allocate, a new metadata block is created just in front of it. 
```c
typedef struct header_data
{
    uint32_t size;
    struct header_data* next_data;
} header_data;
```

This block contains the block size (without the metadata size) and a pointer to the next free block data. We don't store pointers to used blocks. Allocations is 8 byte aligned.