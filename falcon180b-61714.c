//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_THREADS 10
#define MAX_FILE_NAME_LENGTH 20

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char *data;
} File;

File files[MAX_FILES];
int num_files = 0;

pthread_mutex_t file_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t file_cond = PTHREAD_COND_INITIALIZER;

void *thread_func(void *arg) {
    char *message = (char *) arg;
    printf("Thread %s started\n", message);
    sleep(1);
    printf("Thread %s finished\n", message);
    return NULL;
}

int main() {
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        files[i].name[0] = '\0';
        files[i].size = 0;
        files[i].data = NULL;
    }

    pthread_t threads[MAX_THREADS];
    char thread_names[MAX_THREADS][10];

    srand(time(NULL));

    int num_threads = 0;
    while (num_threads < MAX_THREADS) {
        int index = rand() % MAX_FILES;
        if (files[index].name[0] == '\0') {
            sprintf(files[index].name, "file_%d", num_files++);
            files[index].size = rand() % 100;
            files[index].data = (char *) malloc(files[index].size);
            memset(files[index].data, 'a', files[index].size);

            sprintf(thread_names[num_threads], "Thread %d", num_threads+1);
            pthread_create(&threads[num_threads], NULL, thread_func, thread_names[num_threads]);
            num_threads++;
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}