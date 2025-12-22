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
void *sbrkAlloc(size_t size){
    block_t *block = NULL;
    block = sbrk(size);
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

void *getLocMemField(block_t *block){
    return (void *) ((char *) (block + 1) + 1);
}

void printHeap(){
    dummy = head;
    while(1){
        if(dummy->next == NULL) break;
        printf("Memory Location: %p\n", dummy);
        printf("Free Status: %d\n", dummy->free);
        printf("Total Size: %ld\n", dummy->total);
        printf("Next Pointer: %p\n", dummy->next);
        printf("User Field: %p\n", getLocMemField(dummy));
        dummy = dummy->next;
        printf("\n");
    }
    dummy = head;    
}


void *Fmalloc(size_t size){
    void *field = NULL;
    if(head == NULL){
        head = sbrkAlloc(AKB);
        head->free = 0;
        head->total = size;
        field = (void *) ((char *) (head + 1) + 1);   
        head->next = (block_t *) (field + size + 1);
    }
    else{
        dummy = head;
        int idx = searchEmpty();
        // Search previous Node
        while(dummy->next != NULL) dummy = dummy->next;
        setBlockDefaultValue(dummy);

        field = (void *) ((char *)(dummy + 1) + 1);
        dummy->total = size;
        dummy->next = (block_t *) ((char *) (field + size) + 1);
        setBlockDefaultValue(dummy->next);
        dummy = head;
    }
    return field;
}

int main(int argc, char* argv[]){
    int *arr1 = Fmalloc(sizeof(int) * 5);
    char *kata = Fmalloc(sizeof(char) * 50);
    char *arr2 = Fmalloc(sizeof(int) * 7);

    printf("%p\n", arr1);
    printf("%p\n", kata);
    printf("%p\n", arr2);
    
    printf("\n\n");
    printf("HEAP LINKED LIST METADATA:\n");
    printHeap();

    return 0;
}