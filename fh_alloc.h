#ifndef FH_ALLOC_H
#define FH_ALLOC_H

// Function to Export
typedef struct block block_t;
void Ffree(void *ptr);
void *Fmalloc(int size);
void printHeap();
void setBlockDefaultValue(block_t *block);
void *sbrkAlloc(int size);
int searchEmpty(int size, block_t **result);
void *getLocMemField(block_t *block);


#endif