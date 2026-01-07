#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include <stdint.h>
// #include "Fheap_alloc.h"

// STRUCT MEMORY METADATA
typedef struct block{
    int total;                      // Size of memory, by bytes
    bool free;                      // Free = 1, otherwise = 0
    struct block *next;             // Pointer to the next memory field
} block_t;  // 16 Bytes

// MACROS
#define STRUCT_SIZE sizeof(block_t)
#define AKB 128  // 1/4 KB
#define MINIMUM_THRESHOLD 8 // 8 Bytes minimum to split memory

block_t *head = NULL;
block_t *dummy = NULL;
int sbrk_counter = 0;

void setBlockDefaultValue(block_t *block){
    block->free = true;
    block->total = 0;
    block->next = NULL;
}
void *sbrkAlloc(int size){
    block_t *block = NULL;
    block = sbrk(size);
    sbrk_counter++;
    setBlockDefaultValue(block);

    if(block == (void *) -1){
        perror("SBRK nya gagal brok!\n");
        return (void *)1;
    }

    return block;
}

void *searchEmpty(int size){
    void *free_ptr = NULL;
    dummy = head;
    while(dummy != NULL){       
        if(dummy->free == true && dummy->total >= size){
            free_ptr = (void *) dummy;
            return free_ptr;
        }
        else if(dummy->next == NULL){
            return dummy;
        }
        dummy = dummy->next; 
    }
    return (void *) -1;
}

void *getLocMemField(block_t *block){
    return (void *) ((char *) (block + 1) + 1);
}

void printHeap(){
    dummy = head;
    while(dummy->next != NULL){
        printf("Memory Location: %p\n", dummy);
        printf("Free Status: %d\n", dummy->free);
        printf("Total Size: %d\n", dummy->total);
        printf("Next Pointer: %p\n", dummy->next);
        printf("User Field: %p\n", getLocMemField(dummy));
        dummy = dummy->next;
        printf("\n");
    }
}

void Ffree(void *ptr){
    block_t *block = (block_t *) ((char *) ptr - STRUCT_SIZE - 1);
    block->free = 1;
}

void *Fmalloc(size_t size){
    // CASE: If for First Malloc Usage
    void *field = NULL;

    if(head == NULL){
        head = sbrkAlloc(AKB);
        head->free = 0;
        head->total = size;
        field = (void *) ((char *) (head + 1) + 1);   
        head->next = (block_t *) (field + size + 1);
        setBlockDefaultValue(head->next);
        return field;
    }

    // Search Free Memory Space
    block_t *is_empty = (block_t *) searchEmpty(size);

    // CASE: If there is no block memory left, then need to book another block of memory
    if(is_empty == (void *) -1){
        block_t *new_mem_alloc = sbrkAlloc(AKB);
        setBlockDefaultValue(new_mem_alloc);
        dummy = head;
        int node_mem_total = 0;
        while(dummy->next != NULL){
            node_mem_total += 24;
            node_mem_total += dummy->total;
            dummy = dummy->next;
        }

        // Assign to new block memory
        dummy->next = new_mem_alloc;

        // Get to the last node
        dummy = dummy->next;
        dummy->total = size;
        dummy->free = false;
        field = (void *) ((char *) (dummy + 1) + 1);
        return field;
    }
    
    // Check if the memory worth to split
    if(is_empty->total - (STRUCT_SIZE + size) >= STRUCT_SIZE + MINIMUM_THRESHOLD){
        printf("MASUK DI SPLIT WOY!\n");
        dummy = (block_t *) ((char *) is_empty + STRUCT_SIZE + size + 1);
        setBlockDefaultValue(dummy);
        dummy->total = is_empty->total - size;
        dummy->next = is_empty->next;
        is_empty->next = dummy;
        is_empty->free = false;
        is_empty->total = size;
        field = (void *) ((char *) (is_empty + 1) + 1);
        return field;
    }

    dummy = head;

    while(dummy->next != NULL) dummy = dummy->next;

    field = (void *) ((char *)(dummy + 1) + 1);
    dummy->total = size;
    dummy->free = false;
    dummy->next = (block_t *) ((char *) (field + size) + 1);
    setBlockDefaultValue(dummy->next);
    
    return field;
}

int main(int argc, char* argv[]){
    int *arr1 = Fmalloc(sizeof(int) * 2);
    // char *kata = Fmalloc(sizeof(char) * 50);
    char *arr2 = Fmalloc(sizeof(int) * 3);

    // printf("%p\n", arr1);
    // printf("%p\n", kata);
    // printf("%p\n", arr2);
    
    // Ffree(kata);

    // printf("\n\n");
    printHeap();

    return 0;
}