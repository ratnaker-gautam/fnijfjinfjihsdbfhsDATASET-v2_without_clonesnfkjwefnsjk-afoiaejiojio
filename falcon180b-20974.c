//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_THREADS 4

typedef struct {
    char data[1024];
    int length;
    unsigned int checksum;
} file_info;

void *calculate_checksum(void *arg) {
    file_info *file = (file_info *) arg;
    unsigned int checksum = 0;
    int i;

    for (i = 0; i < file->length; i++) {
        checksum += file->data[i];
    }

    file->checksum = checksum;

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    file_info files[NUM_THREADS];
    int i;

    for (i = 0; i < NUM_THREADS; i++) {
        files[i].length = rand() % 1024;
        memset(files[i].data, rand() % 256, files[i].length);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, calculate_checksum, &files[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        printf("File %d checksum: %08X\n", i, files[i].checksum);
    }

    return 0;
}