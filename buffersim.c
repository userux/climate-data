#include <linux/limits.h>
#include <malloc.h>
#include <string.h>

struct job_queue {
        char **job_list;
};

int main() {
        struct job_queue jobs;
        jobs.job_list = malloc(8*sizeof(char *));
        int i;
        for (i = 0; i < 8; i++) {
                jobs.job_list[i]=malloc(PATH_MAX);
        }
        char char1[PATH_MAX] = "home/anas1";
        char char2[PATH_MAX] = "home/anas2";
        char char3[PATH_MAX] = "home/anas3";
        char char4[PATH_MAX] = "home/anas4";
        char char5[PATH_MAX] = "home/anas5";
        char char6[PATH_MAX] = "home/anas6";
        char char7[PATH_MAX] = "home/anas7";
        char char8[PATH_MAX] = "home/anas8";
        strncpy(jobs.job_list[0], char1, PATH_MAX);
        strncpy(jobs.job_list[1], char2, PATH_MAX);
        strncpy(jobs.job_list[2], char3, PATH_MAX);
        strncpy(jobs.job_list[3], char4, PATH_MAX);
        strncpy(jobs.job_list[4], char5, PATH_MAX);
        strncpy(jobs.job_list[5], char6, PATH_MAX);
        strncpy(jobs.job_list[6], char7, PATH_MAX);
        strncpy(jobs.job_list[7], char8, PATH_MAX);
        jobs.job_list = realloc(jobs.job_list, 16*sizeof(char *));
        int j;
        for (j = 0; j < 16; j++) {
                free(jobs.job_list[i]);
        };
        free(jobs.job_list);
}
