// todo
// 1.need to bugproofing my algorithm. there might be a case where q->count == 0 && q->done == 0
// but no thread to signal q->not_empty which make all thread hang indefinitely. ex. if there is 
// only 1 subfolder.
// 2.pthread_con_t need to be initialized. but i don't do it in this code. but
// somehow it is working. the most probable cause is that my code never 
// reach the required condition to signal. 
#include <linux/limits.h>
#include <stddef.h>
#include <stdio.h>
#include <dirent.h>
#include <pthread.h>
#include <time.h>
#include <malloc.h>
#include <string.h>

struct job_queue {
        char **jobs;
        int buf_size;
        int count, head, tail, done;
        int active_jobs;
        pthread_mutex_t mutex;
        pthread_cond_t not_empty;
};

void *walker(void *arg) {
        struct job_queue *q = (struct job_queue *)arg;

        while (1) {

                pthread_mutex_lock(&q->mutex);
                while (q->count == 0 && q->done == 0) {
                        pthread_cond_wait(&q->not_empty, &q->mutex);
                }
                if (q->count == 0 && q->done == 1) {
                        pthread_mutex_unlock(&q->mutex);
                        return NULL;
                }
                char process_job[PATH_MAX];
                strncpy(process_job, q->jobs[q->head], PATH_MAX);
                q->head = (q->head + 1) % 8;
                q->count--;
                q->active_jobs++;
                pthread_mutex_unlock(&q->mutex);

                DIR *dir = opendir(process_job);
                if (!dir) {
                        pthread_mutex_unlock(&q->mutex);
                        printf("Not a directory");
                        return NULL;
                }
                struct dirent *e;
                while ((e = readdir(dir)) != NULL) {
                        if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, ".."))
                                continue;

                        if(e->d_type == DT_DIR) {
                                char add_job[PATH_MAX];
                                snprintf(
                                        add_job, 
                                        PATH_MAX,
                                        "%s/%s", 
                                        process_job, 
                                        e->d_name
                                );
                                // i should add dir/subdir or file found here 
                                // to array and print it later after 
                                // pthread_mutex_unlock
                                pthread_mutex_lock(&q->mutex);
                                if (q->count == q->buf_size && q->done == 0) {
                                        q->buf_size = q->buf_size + 8;
                                        q->jobs = realloc(q->jobs, q->buf_size*sizeof(struct job *));
                                        for (int i = q->buf_size - 8; i < q->buf_size; i++) {
                                                q->jobs[i] = malloc(PATH_MAX);
                                        }
                                }
                                if (q->done ==0) {
                                        q->tail = (q->tail + 1) % 8;
                                        strncpy(q->jobs[q->tail], add_job, PATH_MAX);
                                        q->count++;
                                        pthread_cond_signal(&q->not_empty);
                                }
                                pthread_mutex_unlock(&q->mutex);
                                printf("dir %s\n", add_job);
                        } else {
                                printf("file %s\n", e->d_name);
                        }
                }
                pthread_mutex_lock(&q->mutex);
                q->active_jobs--;
                if (q->count == 0 && q->active_jobs == 0) {
                        q->done = 1;
                        pthread_cond_broadcast(&q->not_empty);
                }
                pthread_mutex_unlock(&q->mutex);
                closedir(dir);
        }
}

int main() {
        printf("Enter complete folder path:");
        char buf_in[PATH_MAX];
        if (fgets(buf_in, PATH_MAX, stdin) != NULL) {
                size_t len = strlen(buf_in);
                if (len > 0 && buf_in[len-1] == '\n') {
                        buf_in[len - 1] = '\0';
                }
        } else {
                fprintf(stderr, "Error reading input\n");
        }
        struct job_queue jobs;
        jobs.buf_size = 8;
        jobs.jobs = malloc(jobs.buf_size*sizeof(struct job *));
        for (int i = 0; i < jobs.buf_size; i++) {
                jobs.jobs[i] = malloc(PATH_MAX);
        } 
        strncpy(jobs.jobs[0], buf_in, PATH_MAX);
        jobs.count = 1;
        jobs.head = 0;
        jobs.tail = 0;
        jobs.done = 0;
        jobs.active_jobs = 0;
        pthread_t p_walker[8];
        pthread_mutex_init(&jobs.mutex, NULL);
        // number 2. see todo list
        pthread_cond_init(&jobs.not_empty, NULL);
        for (int i = 0; i < 8; i++) {
                pthread_create(&p_walker[i], NULL, walker, &jobs);
        }
        for (int i = 0; i < 8; i++) {
                pthread_join(p_walker[i], NULL);
        }
        for (int i = 0; i < jobs.buf_size; i++) {
                free(jobs.jobs[i]);
        }
        free(jobs.jobs);
        pthread_mutex_destroy(&jobs.mutex);
}
