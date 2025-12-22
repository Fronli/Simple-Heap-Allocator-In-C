#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
typedef struct block{
    int free;               // Free = 1, otherwise = 0
    size_t total;           // Size of memory, by bytes
    struct block *next;  // Pointer to the next memory field
} block_t;  

int main(int argc, char *argv[]){
    block_t *block = (block_t *) malloc(sizeof(block_t));
    block->free = 1;
    block->total = 5;
    block->next = NULL;
    void *ptr = (void *) ((char *) (block + 1) + 5);
   
    printf("%p\n", block);
    printf("%p\n", ptr);

    // uintptr_t addr1 = (uintptr_t)block;
    // uintptr_t addr4 = (uintptr_t)ptr;
    // uintptr_t diff = addr4 - addr1; 

    // printf("%ld\n", diff);

    return 0;
}