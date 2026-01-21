
#include <linux/limits.h>
#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

struct job {
        char path[PATH_MAX];
};

struct job_queue {
        struct job jobs[8];
        int count, head, tail;
        pthread_mutex_t mutex;
};

void *walker(void *arg) {
        struct job_queue *q = (struct job_queue *)arg;

        pthread_mutex_lock(&q->mutex);
        printf("You reach a safe point");
        pthread_mutex_unlock(&q->mutex);
        return NULL;
}

int main() {
        printf("Enter complete folder path:");
        char buffer [50];
        int i;
        fgets(buffer, sizeof(buffer), stdin);
        size_t len = strcspn(buffer, "\n");
        struct job path;
        strncpy(path.path, buffer, len);
        path.path[len] = '\0';
        struct job_queue jobs = {
                {
                        path
                }, 1, 1, 0
        };
        pthread_t p_walker[8];
        pthread_mutex_init(&jobs.mutex, NULL);
        for (i = 0; i < 8; i++) {
                pthread_create(&p_walker[i], NULL, walker, &jobs);
        }
        for (i = 0; i < 8; i++) {
                pthread_join(p_walker[i], NULL);
        }
}
