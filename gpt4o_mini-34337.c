//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_THREADS 5

typedef struct {
    char *path;
    long total_size;
    sem_t *mutex;
} ThreadData;

void *calculate_size(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    DIR *dir;
    struct dirent *entry;
    struct stat file_stat;

    dir = opendir(data->path);
    if (!dir) {
        perror("opendir");
        return NULL;
    }

    while ((entry = readdir(dir)) != NULL) {
        char file_path[1024];
        
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        snprintf(file_path, sizeof(file_path), "%s/%s", data->path, entry->d_name);
        if (stat(file_path, &file_stat) == 0) {
            if (S_ISDIR(file_stat.st_mode)) {
                // If it's a directory, create a new thread to calculate size
                ThreadData newData;
                newData.path = strdup(file_path);
                newData.total_size = 0;
                newData.mutex = data->mutex;

                pthread_t new_thread;
                sem_wait(data->mutex);
                pthread_create(&new_thread, NULL, calculate_size, &newData);
                pthread_detach(new_thread); // Detach to avoid memory leak
                sem_post(data->mutex);
            } else {
                // It's a file, add its size
                sem_wait(data->mutex);
                data->total_size += file_stat.st_size;
                sem_post(data->mutex);
            }
        }
    }
    closedir(dir);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    sem_t mutex;
    sem_init(&mutex, 0, 1);
    
    // Initialize thread data
    ThreadData data;
    data.path = argv[1];
    data.total_size = 0;
    data.mutex = &mutex;

    // Create the initial thread
    pthread_t initial_thread;
    pthread_create(&initial_thread, NULL, calculate_size, &data);
    pthread_detach(initial_thread); // Detach to avoid memory leak

    // Give some time for threads to finish (for simplicity)
    sleep(3); 

    printf("Total size of files in '%s': %ld bytes.\n", data.path, data.total_size);
    
    sem_destroy(&mutex);
    return EXIT_SUCCESS;
}