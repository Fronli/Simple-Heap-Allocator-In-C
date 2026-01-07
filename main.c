#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "Fheap_alloc.h"
typedef struct block{
    int isFree;               // Free = 1, otherwise = 0
    int total;           // Size of memory, by bytes
    struct block *next;  // Pointer to the next memory field
} block_t;  

int main(int argc, char *argv[]){
    block_t *kocak = (block_t *) malloc(sizeof(block_t));
    size_t size = 5;
    size -= 6;
    printf("%d\n", (int) size);   
    printf("%ld\n", sizeof(size));   


    return 0;
}