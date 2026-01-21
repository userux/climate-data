#include <string.h>
#include <linux/limits.h>
#include <stdio.h>

int main() {
        char buf_input[PATH_MAX];
        if (fgets(buf_input, PATH_MAX,stdin) != NULL) {
                size_t len = strlen(buf_input);
                if (len > 0 && buf_input[len - 1] == '\n') {
                        buf_input[len - 1] = '\0';
                }
        } else {
                fprintf(stderr, "Error reading input\n");
        }
}
