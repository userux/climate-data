#include <stdio.h>
#include <dirent.h>
#include <string.h>

int main() {
        char buffer [50];
        DIR *folder;
        struct dirent *dirlist;
        printf("Enter complete folder path:");
        fgets(buffer, sizeof(buffer),stdin);
        size_t len = strcspn(buffer, "\n");
        char n_folder[len];
        strncpy(n_folder, buffer, len);
        n_folder[len] = '\0';
        folder = opendir(n_folder);
        if(folder == NULL){
                perror("dir do not exist");
                return(1);
        }
        while((dirlist=readdir(folder)) != NULL ) {
                if (dirlist->d_type == DT_DIR) {
                        printf("dir %s\n", dirlist->d_name);
                } else {
                        printf("file %s\n", dirlist->d_name);
                }
        }
        printf("You entered: %s", buffer);
        return 0;
}
