#include <pthread.h>
#include <stdio.h>

struct job {
        char path[20];
};

struct job_queue {
        struct job jobs[8];
        int count, head;
        pthread_mutex_t mutex;
};

void *my_thread(void *arg) {
        struct job_queue *q = arg;

        pthread_mutex_lock(&q->mutex);
        if (q->count == 0) {
                pthread_mutex_unlock(&q->mutex);
                return NULL;
        }
        printf("This is %s\n", q->jobs[q->head].path);
        q->head = (q->head + 1) % 8;
        q->count--;
        pthread_mutex_unlock(&q->mutex);
        return NULL;
}

int main() {
        struct job_queue jobs = {
                {
                        "Line 0",
                        "Line 1",
                        "Line 2",
                        "Line 3",
                        "Line 4",
                        "Line 5",
                        "Line 6",
                        "Line 7",

                }, 8, 0

        };
        pthread_t p_walker[8];
        pthread_mutex_init(&jobs.mutex, NULL);
        int i;
        for (i = 0; i < 8; i++) {
                pthread_create(&p_walker[i], NULL, my_thread, &jobs);
        }
        for (i=0; i < 8; i++) {
                pthread_join(p_walker[i], NULL);
        }
}
