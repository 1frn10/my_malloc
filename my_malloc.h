#ifndef MY_MALLOC_H
#define MY_MALLOC_H

#include <string.h>
#include <stdint.h>
#include <stdio.h>

#define TOTAL_HEAP_SIZE 6000
#define HEADER_SIZE sizeof(header_data)

#define ALIGN8(size) (size & 0xfffffff8) + 8

typedef struct header_data
{
	uint32_t size;
	struct header_data* next_data;
} header_data;

static unsigned char My_Heap_Section[TOTAL_HEAP_SIZE];
static header_data* heapFirst = (header_data*)My_Heap_Section;

// Function Prototypes
void* my_malloc(size_t);
void* my_calloc(size_t, size_t);
void* my_realloc(void*, size_t);
void my_free(void*);

void Init_Memory()
{
	heapFirst = (header_data*)My_Heap_Section;
	heapFirst->size = TOTAL_HEAP_SIZE - HEADER_SIZE;
	heapFirst->next_data = NULL;
}

void* my_malloc(size_t size)
{
	size = ALIGN8(size);
	header_data* currentBlock;
	header_data* bestBlock;
	uint32_t bestBlockSize;

	currentBlock = heapFirst;
	bestBlock = (header_data*)NULL;
	bestBlockSize = TOTAL_HEAP_SIZE;

	while (currentBlock)
	{
		if ((currentBlock->size >= size + HEADER_SIZE) && (currentBlock->size <= bestBlockSize))
		{
			bestBlock = currentBlock;
			bestBlockSize = currentBlock->size;
		}
		currentBlock = currentBlock->next_data;
	}

	if (bestBlock)
	{
		header_data* newBlock;
		bestBlock->size -= size + HEADER_SIZE;

		newBlock = (header_data*)((unsigned char*)bestBlock + HEADER_SIZE + bestBlock->size);
		newBlock->size = size;
		return (void*)((unsigned char*)newBlock + HEADER_SIZE);
	}

	return NULL;
}

void* my_calloc(size_t nmemb, size_t size)
{
	size_t csize = nmemb * size;
	void* address = my_malloc(csize);
	if (address)
	{
		memset(address, 0, csize);
	}
	return address;
}

void* my_realloc(void* ptr, size_t size)
{
	if (!ptr)
		return my_malloc(size);

	void* address = my_malloc(size);
	if (!address)
		return NULL;

	size_t copySize;
	size_t originalSize = ((header_data*)((unsigned char*)ptr - HEADER_SIZE))->size;

	if (originalSize < size)
		copySize = originalSize;
	else 
		copySize = size;

	memcpy(address, ptr, copySize);
	return address;

	my_free(ptr);

}


void my_free(void* ptr)
{
	if (!ptr)
		return;

	header_data* blockToFree = (header_data*)((unsigned char*)ptr - HEADER_SIZE);
	if (!blockToFree)
		return;

	header_data* prevBlock;
	header_data* nextBlock;

	prevBlock = NULL;
	nextBlock = heapFirst;
	while ((nextBlock) && (nextBlock < blockToFree))
	{
		prevBlock = nextBlock;
		nextBlock = nextBlock->next_data;
	}


	blockToFree->next_data = nextBlock;
	if (prevBlock)
	{
		prevBlock->next_data = blockToFree;
	}

	if ((nextBlock) && (((unsigned char*)blockToFree + HEADER_SIZE + blockToFree->size) == (unsigned char*)nextBlock))
	{
		blockToFree->size = nextBlock->size + HEADER_SIZE;
		blockToFree->next_data = nextBlock->next_data;
	}

	if ((prevBlock) && (((unsigned char*)prevBlock + HEADER_SIZE + prevBlock->size) == (unsigned char*)blockToFree))
	{
		prevBlock->size = blockToFree->size + HEADER_SIZE;
		prevBlock->next_data = blockToFree->next_data;
	}
}	

#endif