#ifndef MEMORY_H
#define MEMORY_H

#include "types.h"

#define TOTAL_PAGES 64
#define PAGE_SIZE 4096

void memory_init(void);
int memory_alloc(int num_pages);
void memory_free(int start_page, int num_pages);
void memory_dump(void);

#endif
