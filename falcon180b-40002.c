//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 20

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    int size;
    int num_readers;
    int num_writers;
    pthread_mutex_t lock;
} File;

File files[MAX_FILES];

void init_file(File *file, char *name, int size) {
    strcpy(file->name, name);
    file->size = size;
    file->num_readers = 0;
    file->num_writers = 0;
    pthread_mutex_init(&file->lock, NULL);
}

int find_file(char *name) {
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(files[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void read_file(int file_id) {
    pthread_mutex_lock(&files[file_id].lock);
    files[file_id].num_readers++;
    pthread_mutex_unlock(&files[file_id].lock);

    printf("Reading file %s\n", files[file_id].name);
    sleep(1);

    pthread_mutex_lock(&files[file_id].lock);
    files[file_id].num_readers--;
    pthread_mutex_unlock(&files[file_id].lock);
}

void write_file(int file_id) {
    pthread_mutex_lock(&files[file_id].lock);
    files[file_id].num_writers++;
    pthread_mutex_unlock(&files[file_id].lock);

    printf("Writing to file %s\n", files[file_id].name);
    sleep(2);

    pthread_mutex_lock(&files[file_id].lock);
    files[file_id].num_writers--;
    pthread_mutex_unlock(&files[file_id].lock);
}

int main() {
    int i;
    pthread_t threads[MAX_FILES];

    init_file(&files[0], "file1.txt", 100);
    init_file(&files[1], "file2.txt", 200);

    for (i = 0; i < MAX_FILES; i++) {
        pthread_create(&threads[i], NULL, (void *)read_file, (void *)&i);
        pthread_create(&threads[i], NULL, (void *)write_file, (void *)&i);
    }

    for (i = 0; i < MAX_FILES; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}