#include <stdio.h>

int main(int argc, char *argv[]){
    int arr[2] = {123, 321};
    int *int_ptr = arr;
    unsigned char *char_ptr = (unsigned char *) arr;
    printf("%p\n", int_ptr);
    printf("%p\n", char_ptr);

    printf("\n\n");
    int_ptr++;
    char_ptr++;

    printf("%p\n", int_ptr);
    printf("%p\n", char_ptr);
    
    return 0;
}