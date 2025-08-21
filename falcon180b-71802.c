//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_FILES 10
#define NUM_THREADS 5

typedef struct {
    char name[20];
    int size;
    int is_deleted;
} file_t;

file_t files[NUM_FILES];

void init_files() {
    int i;
    for (i = 0; i < NUM_FILES; i++) {
        sprintf(files[i].name, "file%d.txt", i);
        files[i].size = i * 10;
        files[i].is_deleted = 0;
    }
}

void *thread_func(void *param) {
    int thread_id = *(int *) param;
    int i;

    for (i = 0; i < NUM_FILES; i++) {
        if (files[i].is_deleted == 0) {
            files[i].is_deleted = 1;
            printf("Thread %d deleted file %s\n", thread_id, files[i].name);
            break;
        }
    }

    pthread_exit(0);
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    init_files();

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}