#include <stdio.h>
#include <unistd.h>
// #include "Fheap_alloc.h"

// STRUCT MEMORY METADATA
typedef struct block{
    int free;               // Free = 1, otherwise = 0
    size_t total;           // Size of memory, by bytes
    struct block *next;  // Pointer to the next memory field
} block_t;  // 24 Bytes

// MACROS
#define STRUCT_SIZE sizeof(block_t)
#define AKB 256  // 1/4 KB
block_t *head = NULL;
block_t *dummy = NULL;

void setBlockDefaultValue(block_t *block){
    block->free = 0;
    block->total = 0;
    block->next = NULL;
}

void *sbrkAlloc(){
    block_t *block = NULL;
    block = sbrk(AKB);
    setBlockDefaultValue(block);

    if(block == (void*) -1){
        perror("SBRK nya gagal brok!\n");
        return (void *)1;
    }

    return block;
}

int searchEmpty(){
    int idx = 0;
    dummy = head;
    while(dummy->next != NULL){
        idx++;
        dummy = dummy->next;
    }
    dummy = head;
    return idx;
}

void printHeap(){
    dummy = head;
    while(dummy != NULL){
        printf("Memory Location: %p\n", dummy);
        printf("Free Status: %d\n", dummy->free);
        printf("Total Size: %ld\n", dummy->total);
        printf("Next Pointer: %p\n", dummy->next);
        dummy = dummy->next;
        printf("\n");
    }
    dummy = head;    
}

void *Fmalloc(size_t size){
    void *field = NULL;
    if(head == NULL){
        head = sbrkAlloc();
        head->free = 0;
        head->total = size;
        field = (void *) (head + 1);    
        head->next = (block_t *) (field + size + 1);
    }
    else{
        dummy = head;
        int idx = searchEmpty();
        // Search previous Node
        while(dummy->next != NULL) dummy = dummy->next;
        setBlockDefaultValue(dummy);

        field = (void *) (head + idx);
        dummy->total = size;
        dummy->next = (block_t *) (field + size + 1);
        setBlockDefaultValue(dummy->next);
        dummy = head;
    }

    return field;
}

int main(int argc, char* argv[]){
    char *kata1 = Fmalloc(sizeof(char) * 50);
    kata1 = "oawkoakwkawokaw";
    printf("%s", kata1);

    printf("\n\n");
    printHeap();

    return 0;
}