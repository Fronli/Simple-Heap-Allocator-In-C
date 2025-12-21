#include <stdio.h>
#include <unistd.h>
// #include <stdlib.h>
#include "Fheap_alloc.h"

int main(int argc, char *argv[]){
    void *heapgw = sbrk(1024);
    void *heapbaru = Fmalloc(sizeof(int) * 5);
    printf("test\n");



    return 0;
}