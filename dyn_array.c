#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <malloc.h>

int main() {
        int *arr;
        char buffer [3];
        int number;
        size_t n = 1;
        arr = malloc(n * sizeof(int));
        while(1) {
                fgets(buffer, sizeof(buffer), stdin);
                if (sscanf(buffer, "%d", &number) ==  1) {
                        arr = realloc(arr, number * sizeof(int));
                        size_t arr_size = malloc_usable_size(arr);
                        printf("You entered %d, arr size %lu", number, arr_size);
                } else {
                        break;
                }
        }
}
