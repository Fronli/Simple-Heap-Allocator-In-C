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
#define STRUCT_SIZE (int) sizeof(block_t)
#define AKB 1024/8  // 1/8 KB
#define MINIMUM_THRESHOLD 8 // 8 Bytes minimum to split memory

block_t *head = NULL;
block_t *dummy = NULL;

void setBlockDefaultValue(block_t *block){
    block->free = true;
    block->total = 0;
    block->next = NULL;
}

void *sbrkAlloc(int size){
    block_t *block = NULL;
  
    if(block == (void *) -1){
        perror("SBRK nya gagal brok!\n");
        return (void *)1;
    }

    block = sbrk(size);
    setBlockDefaultValue(block);

    return block;
}

int searchEmpty(int size, block_t **result){
    dummy = head;
    while(dummy != NULL){
        // CASE 1: Insert Node in the middle of the list
        if(dummy->free == true && dummy->next != NULL){
            *result = dummy;
            return 1;
        }
        // CASE 2: Insert Node to the last
        else if(dummy->next == NULL && dummy->free && dummy->total >= size){
            *result =  dummy;
            return 2;
        }
        dummy = dummy->next;
    }
    //CASE 3: If there's no empty memory left
    return 0;
}

void *getLocMemField(block_t *block){
    return (void *) ((char *) (block + 1) + 1);
}

void printHeap(){
    dummy = head;
    printf("\n\n");
    while(dummy != NULL){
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

void *Fmalloc(int size){
    void *field = NULL;
    // CASE: If for First Malloc Usage
    if(head == NULL){
        head = sbrkAlloc(AKB);
        head->free = 0;
        head->total = size;
        field = (void *) ((char *) (head + 1) + 1);   
        head->next = (block_t *) (field + size + 1);
        setBlockDefaultValue(head->next);
        head->next->total = AKB - (STRUCT_SIZE + size) - (STRUCT_SIZE);
        return field;
    }

    block_t *is_empty = NULL;
    int is_empty_flag = searchEmpty(size, &is_empty);

    // FOR DEBUG PURPOSE ONLY!
    // printf("EMPTY FLAG: %d\tPtr is_empty: %p\n", is_empty_flag, is_empty);

    if(is_empty_flag == 0){
        block_t *new_mem_alloc = sbrkAlloc(AKB);
        if (new_mem_alloc == NULL) {
            return NULL;
        }
        setBlockDefaultValue(new_mem_alloc);

        dummy = head;
        // Get the last node before add the new node
        while(dummy->next != NULL) dummy = dummy->next;

        // Assign to new block memory to the last node
        dummy->next = new_mem_alloc;

        // Get to the new last node
        dummy = dummy->next;
        dummy->free = false;
        dummy->total = size;
        field = (void *) ((char *) (dummy + 1) + 1);
        dummy->next = (block_t *) ((char *) (field + 1) + 1);
        setBlockDefaultValue(dummy->next);
        dummy->next->total = AKB - (STRUCT_SIZE + size) - (STRUCT_SIZE);
        return field;
    }
    else if(is_empty_flag == 1){
        if(is_empty->total - (STRUCT_SIZE + size) >= STRUCT_SIZE + MINIMUM_THRESHOLD){
            field = (void *) ((char *) (is_empty + 1) + 1);
            dummy = (block_t *) ((char *) (field + 1) + 1);
            dummy->free = true;
            dummy->total = is_empty->total - STRUCT_SIZE - size;
            dummy->next = is_empty->next;
            is_empty->free = false;
            is_empty->total = size;
            is_empty->next = dummy;
            return field; 
        }
    }
    else if(is_empty_flag == 2){
        is_empty->free = false;
        field = (void *) ((char *)(is_empty + 1) + 1);        

        // Check if the last node can make another last node
        if(is_empty->total - (size + STRUCT_SIZE) >= (STRUCT_SIZE + MINIMUM_THRESHOLD) && is_empty->total - (size + STRUCT_SIZE) > 0){
            is_empty->next = (block_t *) ((char *) (field + 1) + 1);
            setBlockDefaultValue(is_empty->next);
            is_empty->next->total = is_empty->total - (size + STRUCT_SIZE) - (STRUCT_SIZE);
            is_empty->total = size;
            return field;
        }
        // If the last node doesn't meet the requirement to make another node
        is_empty->next = NULL; 
        return field;
    }
    else{
        printf("GK TAU ERROR APA WOY!\n");
        return NULL;
    }
}

int main(int argc, char* argv[]){
    int *arr1 = Fmalloc(sizeof(int) * 2);
    char *kata1 = Fmalloc(sizeof(char) * 50);
    char *arr2 = Fmalloc(sizeof(int) * 5);

    printf("\narr1: %p\n", arr1);
    printf("kata1: %p\n", kata1);
    printf("arr2: %p\n", arr2);

    Ffree(kata1);

    int *angka1 = Fmalloc(sizeof(int) * 3);
    printf("angka1: %p\n", angka1); 

    printHeap();



    return 0;
}