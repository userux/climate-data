#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

int main() {
        int *d_arr;
        int c_arr[8] = {1,2,3,4,5,6,7,8};
        size_t n = 8;
        size_t len = 15;
        d_arr = malloc(n * sizeof(int));
        if (d_arr == NULL) {
                return 1;
        } else {
                for (int i = 0; i < 8; i++)
                        d_arr[i] = c_arr[i];
                return 0;
        }
        free(d_arr);
}
