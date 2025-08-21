//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_PATH 1024
#define MAX_THREADS 10

typedef struct {
    char path[MAX_PATH];
    long total_size;
} DirectoryInfo;

void *analyze_directory(void *arg) {
    DirectoryInfo *dir_info = (DirectoryInfo *)arg;
    struct stat st;
    DIR *dir;
    struct dirent *entry;
    long size = 0;

    if ((dir = opendir(dir_info->path)) == NULL) {
        perror("opendir");
        pthread_exit(NULL);
    }

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue; // Skip "." and ".."
        }

        char full_path[MAX_PATH];
        snprintf(full_path, sizeof(full_path), "%s/%s", dir_info->path, entry->d_name);
        
        if (stat(full_path, &st) == -1) {
            perror("stat");
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            DirectoryInfo subdir_info = {.total_size = 0};
            snprintf(subdir_info.path, sizeof(subdir_info.path), "%s", full_path);
            analyze_directory(&subdir_info); // Recursive call for sub-directories
            size += subdir_info.total_size;
        } else {
            size += st.st_size;
        }
    }

    closedir(dir);
    dir_info->total_size = size;
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory1> <directory2> ... <directoryN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    pthread_t threads[MAX_THREADS];
    DirectoryInfo dir_infos[MAX_THREADS];
    int thread_count = 0;

    for (int i = 1; i < argc && thread_count < MAX_THREADS; i++) {
        snprintf(dir_infos[thread_count].path, sizeof(dir_infos[thread_count].path), "%s", argv[i]);
        dir_infos[thread_count].total_size = 0;

        if (pthread_create(&threads[thread_count], NULL, analyze_directory, &dir_infos[thread_count]) != 0) {
            perror("pthread_create");
            return EXIT_FAILURE;
        }
        thread_count++;
    }

    for (int j = 0; j < thread_count; j++) {
        pthread_join(threads[j], NULL);
    }

    printf("\nDisk Space Usage:\n");
    for (int j = 0; j < thread_count; j++) {
        printf("Directory: %s, Size: %ld bytes\n", dir_infos[j].path, dir_infos[j].total_size);
    }

    return EXIT_SUCCESS;
}