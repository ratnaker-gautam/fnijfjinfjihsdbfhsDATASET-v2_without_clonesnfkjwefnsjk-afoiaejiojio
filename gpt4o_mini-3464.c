//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>
#include <sys/statvfs.h>
#include <sys/types.h>
#include <dirent.h>

#define NUM_THREADS 3
#define BUFFER_SIZE 256

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    char *path;
    long free_space;
} DirectoryInfo;

void* get_free_space(void *arg) {
    DirectoryInfo *dir_info = (DirectoryInfo *)arg;
    struct statvfs stat;

    if (statvfs(dir_info->path, &stat) != 0) {
        perror("Failed to get file system statistics");
        pthread_exit(NULL);
    }

    pthread_mutex_lock(&mutex);
    dir_info->free_space = stat.f_bfree * stat.f_bsize;
    pthread_mutex_unlock(&mutex);

    pthread_exit(NULL);
}

void* list_files(void *arg) {
    char *path = (char *)arg;
    DIR *dir;
    struct dirent *entry;

    if (!(dir = opendir(path))) {
        perror("Failed to open directory");
        pthread_exit(NULL);
    }

    printf("Files in %s:\n", path);
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] != '.') // Ignore hidden files
            printf("  %s\n", entry->d_name);
    }
    closedir(dir);
    pthread_exit(NULL);
}

void* monitor_free_space(void *arg) {
    DirectoryInfo *dir_info = (DirectoryInfo *)arg;

    while (1) {
        pthread_mutex_lock(&mutex);
        printf("Free space in %s: %ld bytes\n", dir_info->path, dir_info->free_space);
        pthread_mutex_unlock(&mutex);
        sleep(5); // Report every 5 seconds
    }

    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    DirectoryInfo dir_info;
    dir_info.path = argv[1];
    dir_info.free_space = 0;

    pthread_t threads[NUM_THREADS];

    pthread_create(&threads[0], NULL, get_free_space, (void *)&dir_info);
    pthread_create(&threads[1], NULL, list_files, (void *)dir_info.path);
    pthread_create(&threads[2], NULL, monitor_free_space, (void *)&dir_info);

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    return EXIT_SUCCESS;
}