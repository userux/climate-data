// todo
// 1.if i could somehow put struct job_queue declaration outside of main
// function, i probably could dismiss pthread_cond_wait for main function
// 2.need to specify done condition, because as of now only run once and 
// exit
// 3.hanged when pthread_cond not inititiated. but docs stated that  initiation
// only when needed when custom cond neede. my previous program also run fine
// without initiating the pthread_cond. NB. actually initiation is always needed
// 4.fix the segmentation fault error by uncommenting printf
// what the ...???
#include <bits/posix2_lim.h>
#include <sys/stat.h>
#include <linux/limits.h>
#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

struct job_queue {
        char jobs[8][LINE_MAX];
        int count, head, tail, done;
        pthread_mutex_t mutex;
        pthread_cond_t not_empty;
        pthread_cond_t not_full;
};

void *walker(void *arg) {
        struct job_queue *q = arg;
        mkdir("/home/anas/climate-data/result", 755);
        char line[LINE_MAX];
        FILE *csv_file;
        csv_file = 
                fopen(
                "/home/anas/climate-data/Indian_Climate_Dataset_2024_2025.csv",
                "r"
                );
        if (!csv_file) {
                perror("file not exist");
                return NULL;
        }
        while (fgets(line, LINE_MAX, csv_file) != NULL) {
                pthread_mutex_lock(&q->mutex);

                while (q->count == 8) {
                        pthread_cond_wait(&q->not_full, &q->mutex);
                }

                strncpy(q->jobs[q->head], line, LINE_MAX);
                q->head = (q->head + 1) % 8;
                q->count++;
                pthread_cond_signal(&q->not_empty);
                pthread_mutex_unlock(&q->mutex);
        }
        pthread_mutex_lock(&q->mutex);
        q->done = 1;
        pthread_cond_broadcast(&q->not_empty);
        pthread_mutex_unlock(&q->mutex);
        fclose(csv_file);
        return NULL;
}

void *worker(void *arg) {
        struct job_queue *q = arg;

        FILE *file_stream;
        char line[LINE_MAX];
        char ln_toprint[LINE_MAX];
        char file[PATH_MAX];
        char *saveptr;
        char *token;
        for (;;) {
                pthread_mutex_lock(&q->mutex);

                while (q->count == 0 && q->done == 0) {
                        pthread_cond_wait(&q->not_empty, &q->mutex);
                }

                if (q->count == 0 && q->done == 1) {
                        pthread_mutex_unlock(&q->mutex);
                        return NULL;
                }

                strncpy(line, q->jobs[q->tail], LINE_MAX);
                strncpy(ln_toprint, q->jobs[q->tail], LINE_MAX);
                q->tail = (q->tail + 1) % 8;
                q->count--;
                pthread_cond_signal(&q->not_full);
                pthread_mutex_unlock(&q->mutex);
                // need a grouping algorithm here
                token = strtok_r(line, ",", &saveptr);
                token = strtok_r(NULL, ",", &saveptr);
                snprintf(
                                file, 
                                PATH_MAX, 
                                "%s/%s", 
                                "/home/anas/climate-data/result", 
                                token
                        );
                // printf("%s\n", file);
                file_stream = fopen(file, "a");
                // if (file_stream == NULL) {
                //         perror("Error opening file");
                //         return NULL;
                // }
                fprintf(file_stream, "%s", ln_toprint);
                fclose(file_stream);
        }
}

int main() {
        struct job_queue jobs;
        jobs.count = 0;
        jobs.head = 0;
        jobs.tail = 0;
        jobs.done = 0;
        pthread_mutex_init(&jobs.mutex, NULL);
        pthread_cond_init(&jobs.not_empty, NULL);
        pthread_cond_init(&jobs.not_full, NULL);
        pthread_t p_walker;
        pthread_t p_worker[8];
        for (int i = 0; i < 8; i++) {
                pthread_create(&p_worker[i], NULL, worker, &jobs);
        }
        pthread_create(&p_walker, NULL, walker, &jobs);
        // do i need this line?
        for (int i =0; i < 8; i++) {
                pthread_join(p_worker[i], NULL);
        }
        pthread_join(p_walker, NULL);
        pthread_mutex_destroy(&jobs.mutex);
}
