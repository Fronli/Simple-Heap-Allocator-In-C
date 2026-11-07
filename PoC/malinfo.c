#include <stdio.h>
#include <unistd.h>
#define AKB 1024
#define STRUCT_SIZE sizeof(block_t)
typedef struct block{
    int free;
    size_t total;
    struct block *next;
} block_t;  // 24 Bytes


int main(int argc, char* argv[]){
    block_t *block1 = sbrk(0);
    sbrk(AKB + (sizeof(int) * 5));

    block1->free = 1;
    block1->total = STRUCT_SIZE + (sizeof(int) * 5);
    block1->next = NULL;

    void *arr = block1 + STRUCT_SIZE;
    int *intarr = (int*) arr;
    intarr[0] = 123;
    intarr[1] = 234;
    intarr[2] = 345;
    intarr[3] = 456;
    intarr[4] = 567;
    
    for(int i = 0; i < 5; i++) printf("%d  ", intarr[i]);

    return 0;
}