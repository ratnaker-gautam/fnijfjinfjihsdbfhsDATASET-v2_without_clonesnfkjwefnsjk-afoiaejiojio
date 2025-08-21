//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_FILES 10
#define FILENAME_SIZE 20

typedef struct {
    char name[FILENAME_SIZE];
    int size;
    int is_open;
    pthread_mutex_t lock;
} File;

File file_system[MAX_FILES];

void* file_operation(void* arg) {
    int file_index = *((int*)arg);

    // Open the file
    pthread_mutex_lock(&file_system[file_index].lock);
    if (file_system[file_index].is_open) {
        printf("File %s is already open by another thread.\n", file_system[file_index].name);
    } else {
        file_system[file_index].is_open = 1;
        printf("Thread %ld opened file %s.\n", pthread_self(), file_system[file_index].name);
        pthread_mutex_unlock(&file_system[file_index].lock);

        // Simulate reading/writing the file
        sleep(1); // Simulating IO operation

        // Close the file
        pthread_mutex_lock(&file_system[file_index].lock);
        file_system[file_index].is_open = 0;
        printf("Thread %ld closed file %s.\n", pthread_self(), file_system[file_index].name);
        pthread_mutex_unlock(&file_system[file_index].lock);
    }
    return NULL;
}

void initialize_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        snprintf(file_system[i].name, FILENAME_SIZE, "file%d.txt", i);
        file_system[i].size = rand() % 100; // Assign random file sizes
        file_system[i].is_open = 0;
        pthread_mutex_init(&file_system[i].lock, NULL);
    }
}

void cleanup_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        pthread_mutex_destroy(&file_system[i].lock);
    }
}

int main() {
    srand(time(NULL));
    initialize_file_system();

    pthread_t threads[5];
    int file_indices[5];

    // Create threads to operate on random files
    for (int i = 0; i < 5; i++) {
        file_indices[i] = rand() % MAX_FILES; // Randomly choose a file
        if (pthread_create(&threads[i], NULL, file_operation, &file_indices[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    cleanup_file_system();
    return 0;
}