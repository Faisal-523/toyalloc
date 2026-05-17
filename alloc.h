#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdlib.h>

#define PAGESIZE 4096 //size of memory to allocate from OS
#define MINALLOC 8 //allocations will be 8 bytes or multiples of it

typedef struct block
{
	size_t offset;
	size_t size;
	int free;
	struct block *next;
}block_t;

// function declarations
int init_alloc();
int cleanup();
char *alloc(size_t);
void dealloc(char *);
