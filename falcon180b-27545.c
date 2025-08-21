//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_FILES 5
#define MAX_FILE_NAME_LEN 100
#define MAX_FILE_SIZE 10000

typedef struct {
    char file_name[MAX_FILE_NAME_LEN];
    char file_data[MAX_FILE_SIZE];
    sem_t file_lock;
} File;

File files[NUM_FILES];

void init_file(File *file, char *name) {
    strcpy(file->file_name, name);
    sem_init(&file->file_lock, 0, 1);
}

void *file_sync(void *arg) {
    int i;
    File *file = arg;
    char *file_data;

    for(i=0; i<NUM_FILES; i++) {
        if(strcmp(file->file_name, files[i].file_name) == 0) {
            sem_wait(&files[i].file_lock);
            sem_wait(&file->file_lock);
            memcpy(file->file_data, files[i].file_data, MAX_FILE_SIZE);
            sem_post(&files[i].file_lock);
            sem_post(&file->file_lock);
            break;
        }
    }

    if(i == NUM_FILES) {
        printf("File not found\n");
        exit(1);
    }
}

int main() {
    int i;
    pthread_t threads[NUM_FILES];

    for(i=0; i<NUM_FILES; i++) {
        init_file(&files[i], "file");
        sem_init(&files[i].file_lock, 0, 1);
        pthread_create(&threads[i], NULL, file_sync, &files[i]);
    }

    for(i=0; i<NUM_FILES; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}