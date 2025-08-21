//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_FILE_NAME 256
#define MAX_THREADS 4
#define BUFFER_SIZE 1024

typedef struct {
    char *dir_name;
    int thread_id;
} thread_data;

void *scan_directory(void *arg);
int recover_file(const char *file_path);

void *scan_directory(void *arg) {
    thread_data *data = (thread_data *)arg;
    DIR *dir;
    struct dirent *entry;

    if ((dir = opendir(data->dir_name)) == NULL) {
        perror("opendir failed");
        pthread_exit(NULL);
    }

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_type == DT_REG) {  // Regular files
            char full_path[MAX_FILE_NAME];
            snprintf(full_path, sizeof(full_path), "%s/%s", data->dir_name, entry->d_name);
            printf("Thread %d scanning file: %s\n", data->thread_id, full_path);
            if (recover_file(full_path) == 0) {
                printf("Thread %d successfully recovered: %s\n", data->thread_id, full_path);
            }
        }
    }

    closedir(dir);
    pthread_exit(NULL);
}

int recover_file(const char *file_path) {
    // Simulating file recovery with a dummy condition
    struct stat st;
    if (stat(file_path, &st) == 0) {
        // Assume that we can recover files smaller than 1KB for demonstration.
        if (st.st_size < BUFFER_SIZE) {
            return 0;  // Simulate successful recovery
        }
    }
    return -1;  // Simulated failure to recover
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return EXIT_FAILURE;
    }

    pthread_t threads[MAX_THREADS];
    thread_data thread_args[MAX_THREADS];

    // Initialize and create threads.
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_args[i].dir_name = argv[1];
        thread_args[i].thread_id = i + 1;
        if (pthread_create(&threads[i], NULL, scan_directory, (void *)&thread_args[i]) != 0) {
            perror("Failed to create thread");
            return EXIT_FAILURE;
        }
    }

    // Join threads to ensure all complete.
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("File scanning completed.\n");
    return EXIT_SUCCESS;
}