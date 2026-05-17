#include "alloc.h"


static char *mem_page;
static block_t *head;

static block_t* block_create(size_t offset, size_t size, int free)
{
	block_t *ptr = malloc(sizeof(block_t));
	ptr->offset = offset;
	ptr->size = size;
	ptr->free = free;

	return ptr;
}

int init_alloc()
{
	mem_page = (char*)mmap(NULL, PAGESIZE, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
	if(mem_page == MAP_FAILED)
	{
		printf("MMAP failed\n");
		return -1;
	}
	printf("mmap pointer = %p\n", mem_page);


	head = block_create(0, PAGESIZE, 1);
	head->next = NULL;

	return 0;
}

char* alloc(size_t siz)
{
	block_t *p = head;
	block_t *new;
	while(p != NULL)
	{
		if(p->size >= siz && p->free == 1)
		{
			if(p->size > siz)
			{
				new = block_create(p->offset + siz, p->size-siz, 1);
				new->next = p->next;
				p->next = new;
			}
			p->size = siz;
			p->free = 0;
			return mem_page + p->offset;
		}
		p = p->next;
	}
	return NULL;
}

void dealloc(char *p)
{
	block_t *h = head;
	block_t *tmp;

	while(h != NULL)
	{
		if(h->offset == p-mem_page)
		{
			h->free = 1;
			if(h->next && h->next->free == 1)
			{
				tmp = h->next;
				h->next = tmp->next;
				h->size += tmp->size;
				free(tmp);		
			}
		}
		h = h->next;
	}

	h = head;
	while(h != NULL)
	{
		if(h->free == 1 && h->next && h->next->free == 1)
		{
			tmp = h->next;
			h->next = tmp->next;
			h->size += tmp->size;
			free(tmp);		
		}
		h = h->next;
	}
}

int cleanup()
{
	int err;
	block_t *ptr = head;
	block_t *n;
	while(ptr != NULL)
	{
		n = ptr->next;
		free(ptr);
		ptr = n;
	}
	err = munmap((void*)mem_page, PAGESIZE);
	if(err)
	{
		printf("MUNMAP failed\n");
		return err;
	}
	return 0;
}

