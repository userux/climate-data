
#include <stdio.h>
#include <string.h>

int main() {
        char buffer [50];
        printf("Enter complete folder path:");
        fgets(buffer, sizeof(buffer),stdin);
        size_t len = strcspn(buffer, "\n");
        char n_folder[len];
        strncpy(n_folder, buffer, len);
        // n_folder[len] = '\0';
        printf("You entered: %s", n_folder);
        return 0;
}
