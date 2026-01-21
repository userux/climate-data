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

        while (1) {

                pthread_mutex_lock(&q->mutex);
                if (q->count == 0 && q->head == q->tail) {
                        pthread_mutex_unlock(&q->mutex);
                        return NULL;
                }

                q->head = (q->head + 1) % 8;
                q->count--;
                DIR *dir = opendir(q->jobs[q->head].path);

                struct dirent *e;
                while ((e = readdir(dir)) != NULL) {
                        if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, ".."))
                                continue;

                        if(e->d_type == DT_DIR) {
                                struct job add_job;
                                snprintf(add_job.path, PATH_MAX,
                                         "%s/%s\n", q->jobs[q->head].path, e->d_name);
                                q->jobs[q->tail] = add_job;
                                q->tail = (q->tail + 1) % 8;
                                q->count++;
                        } else {
                                printf("file %s\n", e->d_name);
                        }
                }
                closedir(dir);
                pthread_mutex_unlock(&q->mutex);
        }
}

int main() {
        int i;
        struct job_queue jobs; 
        jobs.count = 1;
        jobs.head = 1;
        jobs.tail = 0;
        pthread_t p_walker[8];
        pthread_mutex_init(&jobs.mutex, NULL);
        for (i = 0; i < 8; i++) {
                pthread_create(&p_walker[i], NULL, walker, &jobs);
        }
        for (i = 0; i < 8; i++) {
                pthread_join(p_walker[i], NULL);
        }
}
