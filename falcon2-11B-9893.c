//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_FILES 10
#define MAX_NAME_LEN 10
#define MAX_SIZE_LEN 10

struct file_data {
    char name[MAX_NAME_LEN];
    char size[MAX_SIZE_LEN];
};

struct file_data files[MAX_FILES];
int num_files = 0;

void* create_file(void* arg) {
    struct file_data* file = (struct file_data*)arg;
    printf("Creating file: %s\n", file->name);
    // Simulate file creation
    sleep(1);
    printf("File creation complete\n");
    pthread_exit(NULL);
}

void* read_file(void* arg) {
    struct file_data* file = (struct file_data*)arg;
    printf("Reading file: %s\n", file->name);
    // Simulate file reading
    sleep(1);
    printf("File reading complete\n");
    pthread_exit(NULL);
}

void* write_file(void* arg) {
    struct file_data* file = (struct file_data*)arg;
    printf("Writing to file: %s\n", file->name);
    // Simulate file writing
    sleep(1);
    printf("File writing complete\n");
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[3];
    struct file_data files[MAX_FILES];
    int num_files = 0;

    for (int i = 0; i < MAX_FILES; i++) {
        files[i].name[0] = 'F';
        files[i].size[0] = 'A';
        files[i].size[1] = 'R';
        files[i].size[2] = 'A';
        files[i].size[3] = 'Y';
    }

    pthread_create(&threads[0], NULL, create_file, &files[0]);
    pthread_create(&threads[1], NULL, read_file, &files[1]);
    pthread_create(&threads[2], NULL, write_file, &files[2]);

    pthread_join(threads[0], NULL);
    pthread_join(threads[1], NULL);
    pthread_join(threads[2], NULL);

    return 0;
}