//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_PATH 1024
#define NUM_THREADS 4

typedef struct {
    char path[MAX_PATH];
    struct stat stat_buf;
} file_info_t;

void *thread_func(void *arg) {
    file_info_t *file_info = (file_info_t *) arg;
    printf("Thread %d analyzing %s\n", pthread_self(), file_info->path);
    analyze_directory(file_info->path, &file_info->stat_buf);
    return NULL;
}

void analyze_directory(char *dir_path, struct stat *stat_buf) {
    DIR *dp;
    struct dirent *dir;
    dp = opendir(dir_path);

    if (dp!= NULL) {
        while ((dir = readdir(dp))!= NULL) {
            if (dir->d_type == DT_DIR) {
                char subdir_path[MAX_PATH];
                sprintf(subdir_path, "%s/%s", dir_path, dir->d_name);
                analyze_directory(subdir_path, stat_buf);
            } else {
                stat(dir->d_name, stat_buf);
            }
        }
        closedir(dp);
    }
}

int main() {
    char root_path[MAX_PATH];
    getcwd(root_path, MAX_PATH);

    pthread_t threads[NUM_THREADS];
    file_info_t file_info[NUM_THREADS];

    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        sprintf(file_info[i].path, "%s/thread_%d", root_path, i);
        pthread_create(&threads[i], NULL, thread_func, &file_info[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}