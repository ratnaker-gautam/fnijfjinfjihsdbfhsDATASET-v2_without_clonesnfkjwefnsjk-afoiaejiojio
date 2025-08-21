//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <sys/stat.h>

typedef struct {
    char *path;
    int thread_id;
} thread_data_t;

void *monitor_thread(void *data) {
    thread_data_t *thread_data = (thread_data_t *) data;
    int thread_id = thread_data->thread_id;
    char *path = thread_data->path;

    while (1) {
        struct stat st;
        if (stat(path, &st) == 0) {
            printf("Thread %d: File %s has been modified.\n", thread_id, path);
            break;
        }
        sleep(1);
    }

    return NULL;
}

void *file_synchronizer(void *data) {
    thread_data_t *thread_data = (thread_data_t *) data;
    int thread_id = thread_data->thread_id;
    char *path = thread_data->path;

    while (1) {
        FILE *fp;
        fp = fopen(path, "r");
        if (fp == NULL) {
            continue;
        }

        char buffer[1024];
        while (fgets(buffer, sizeof(buffer), fp)!= NULL) {
            printf("Thread %d: %s", thread_id, buffer);
        }

        fclose(fp);
        sleep(1);
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    pthread_t threads[2];

    thread_data_t data1, data2;
    data1.path = "file1.txt";
    data1.thread_id = 1;

    data2.path = "file2.txt";
    data2.thread_id = 2;

    pthread_create(&threads[0], NULL, file_synchronizer, &data1);
    pthread_create(&threads[1], NULL, file_synchronizer, &data2);

    pthread_join(threads[0], NULL);
    pthread_join(threads[1], NULL);

    return 0;
}