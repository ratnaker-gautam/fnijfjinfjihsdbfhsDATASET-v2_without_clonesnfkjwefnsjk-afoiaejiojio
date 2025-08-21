//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PATH 4096
#define NUM_THREADS 4

typedef struct {
    char path[MAX_PATH];
    long long total_size;
} DirInfo;

void *analyze_directory(void *arg) {
    DirInfo *dir_info = (DirInfo *)arg;
    DIR *dir = opendir(dir_info->path);
    struct dirent *entry;
    struct stat file_stats;
    
    if (!dir) {
        perror("opendir");
        pthread_exit(NULL);
    }

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            char full_path[MAX_PATH];
            snprintf(full_path, sizeof(full_path), "%s/%s", dir_info->path, entry->d_name);
            
            if (stat(full_path, &file_stats) == 0) {
                if (S_ISDIR(file_stats.st_mode)) {
                    DirInfo sub_dir_info;
                    strncpy(sub_dir_info.path, full_path, MAX_PATH);
                    sub_dir_info.total_size = 0;
                    
                    pthread_t sub_thread;
                    pthread_create(&sub_thread, NULL, analyze_directory, &sub_dir_info);
                    pthread_join(sub_thread, NULL);
                    dir_info->total_size += sub_dir_info.total_size;
                } else {
                    dir_info->total_size += file_stats.st_size;
                }
            }
        }
    }
    
    closedir(dir);
    pthread_exit(NULL);
}

void print_disk_usage(const char *path) {
    pthread_t threads[NUM_THREADS];
    DirInfo dir_infos[NUM_THREADS];
    long long total_size = 0;

    for (int i = 0; i < NUM_THREADS; i++) {
        snprintf(dir_infos[i].path, sizeof(dir_infos[i].path), "%s", path);
        dir_infos[i].total_size = 0;
        pthread_create(&threads[i], NULL, analyze_directory, &dir_infos[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_size += dir_infos[i].total_size;
    }

    printf("Total Disk Usage for '%s': %lld bytes\n", path, total_size);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory_path>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Analyze the provided directory and print disk usage
    print_disk_usage(argv[1]);
    
    return 0;
}