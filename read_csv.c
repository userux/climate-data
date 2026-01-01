#include <stdio.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_LENGTH 256

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    char *saveptr;

    fp = fopen("Indian_Climate_Dataset_2024_2025.csv", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        // Remove trailing newline character
        line[strcspn(line, "\n")] = 0;

        // Parse data
        token = strtok_r(line, ",", &saveptr);
        while (token != NULL) {
            // Process each token (e.g., print or store it)
            printf("Field: %s\n", token);
            // Move to the next token
            token = strtok_r(NULL, ",", &saveptr);
        }
        printf("-- End of Row --\n");
    }

    fclose(fp);

    return 0;
}

