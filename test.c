#include <stdio.h>
#include <stdint.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
typedef struct block{
    int total;           // Size of memory, by bytes    
    bool free;               // Free = 1, otherwise = 0
    uint8_t block_fragment_num;
    struct block *next;  // Pointer to the next memory field
} block_t;  
void test(block_t **blockmasuk){
    block_t *blockbaru = (block_t *) malloc(sizeof(block_t) * 1);
    printf("FUNC: %p\n", blockbaru);
    *blockmasuk = blockbaru;
}

int main(int argc, char *argv[]){
    block_t *block1 = NULL;

    printf("%p\n", block1);
    test(&block1);
    printf("%p\n", block1);


    
    return 0;
}