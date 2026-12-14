#include <stdio.h>
#include "fh_alloc.h"

int main(int argc, char *argv[]){
    int *numbers = Fmalloc(5 * sizeof *numbers);

    if (numbers == NULL) {
        return 1;
    }

    for (int i = 0; i < 5; i++) {
        numbers[i] = (i + 1) * 10;
    }

    printf("Isi array: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    printHeap();

    Ffree(numbers);
    numbers = NULL;
    
    return 0;
}

// int main(int argc, char *argv[]){
//     int *numbers = Fmalloc(5 * sizeof *numbers);

//     if (numbers == NULL) {
//         return 1;
//     }

//     for (int i = 0; i < 5; i++) {
//         numbers[i] = (i + 1) * 10;
//     }

//     printf("Isi array: ");
//     for (int i = 0; i < 5; i++) {
//         printf("%d ", numbers[i]);
//     }
//     printf("\n");

//     Ffree(numbers);
//     numbers = NULL;

//     return 0;
// }

