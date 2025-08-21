//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_THREADS 4
#define MAX_PATH 1024

typedef struct {
    char *path;
    long total_size;
} dir_info_t;

typedef struct {
    dir_info_t *info;
    int thread_id;
} thread_data_t;

void *analyze_directory(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    DIR *dir;
    struct dirent *entry;
    struct stat file_stat;

    dir = opendir(data->info->path);
    if (dir == NULL) {
        perror("Error opening directory");
        return NULL;
    }

    long total_size = 0;
    while ((entry = readdir(dir)) != NULL) {
        // Skip "." and ".."
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        char full_path[MAX_PATH];
        snprintf(full_path, sizeof(full_path), "%s/%s", data->info->path, entry->d_name);

        if (stat(full_path, &file_stat) == 0) {
            if (S_ISREG(file_stat.st_mode)) {
                total_size += file_stat.st_size;
            } else if (S_ISDIR(file_stat.st_mode)) {
                // Create data for the new thread to handle this directory
                dir_info_t new_dir_info = {full_path, 0};
                thread_data_t new_thread_data = {&new_dir_info, data->thread_id + 1};

                // Create a new thread
                pthread_t new_thread;
                pthread_create(&new_thread, NULL, analyze_directory, &new_thread_data);
                pthread_detach(new_thread); // Detach the thread to free resources automatically
            }
        }
    }

    closedir(dir);
    printf("Thread %d: Analyzed %s, Total Size: %ld bytes\n", data->thread_id, data->info->path, total_size);
    data->info->total_size += total_size; // Update the total size for the directory being processed

    return NULL;
}

void start_analysis(const char *start_directory) {
    dir_info_t root_info = { (char *)start_directory, 0 };
    thread_data_t root_data = { &root_info, 0 };

    pthread_t main_thread;
    pthread_create(&main_thread, NULL, analyze_directory, &root_data);
    pthread_join(main_thread, NULL);

    printf("Total size of '%s': %ld bytes\n", start_directory, root_info.total_size);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    start_analysis(argv[1]);
    return EXIT_SUCCESS;
}