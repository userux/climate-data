#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

int main() {
        char **d_arr;
        char c_arr[8][9] = {
                "1 this i",
                "2 this i",
                "3 this i",
                "4 this i",
                "5 this i",
                "6 this i",
                "7 this i",
                "8 this i"
        };
        size_t n = 8;
        d_arr = malloc(n * sizeof(char *));
        if (d_arr == NULL) {
                return 1;
        } else {
                for (int i = 0; i < 8; i++) {
                        d_arr[i] = c_arr[i];
                        printf("%s", d_arr[i]);
                }
                return 0;
        }
        free(d_arr);
}
