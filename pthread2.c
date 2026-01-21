#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <dirent.h>
#include <time.h>

void *my_thread(void *arg) {
        char *n_folder = (char *)arg;
        DIR *folder;
        folder = opendir(n_folder);
        struct dirent *dirlist;
        if(folder == NULL) {
                perror("dir does not exist");
        }
        while((dirlist=readdir(folder)) != NULL ) {
                if (dirlist->d_type == DT_DIR) {
                        printf("dir %s\n", dirlist->d_name);
                } else {
                        printf("file %s\n", dirlist->d_name);
                }
        }
        return NULL;
}

int main() {
        char buffer [50];
        printf("Enter complete folder path:");
        fgets(buffer, sizeof(buffer), stdin);
        size_t len = strcspn(buffer, "\n");
        char n_folder[len];
        strncpy(n_folder, buffer, len);
        n_folder[len] = '\0';
        pthread_t thread;
        pthread_create(&thread, NULL, my_thread, n_folder);
        pthread_join(thread, NULL);
}
