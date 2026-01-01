#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

int main() {
        int *arr;
        size_t n = 8;
        arr = malloc(n * sizeof(int));
        if (arr == NULL) {
                return 1;
        } else {
                for (int i = 0; i < 8; i++)
                        arr[i] = i + 1;
                return 0;
        }
        free(arr);
}
