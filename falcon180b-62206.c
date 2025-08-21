//Falcon-180B DATASET v1.0 Category: Data mining ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_WORKERS 4
#define MAX_DATA_SIZE 100000

typedef struct {
    int id;
    char *data;
    int data_size;
} worker_data_t;

void *worker_thread(void *arg) {
    worker_data_t *data = (worker_data_t*) arg;
    int i, j;
    int count = 0;
    char *substring = "the";
    int substring_size = strlen(substring);

    for(i = 0; i < data->data_size; i++) {
        if(i + substring_size <= data->data_size) {
            for(j = 0; j < substring_size; j++) {
                if(data->data[i + j]!= substring[j]) {
                    break;
                }
            }
            if(j == substring_size) {
                count++;
            }
        }
    }

    printf("Worker %d found %d occurrences of \"%s\" in data\n", data->id, count, substring);

    pthread_exit(0);
}

int main() {
    pthread_t workers[NUM_WORKERS];
    worker_data_t worker_data[NUM_WORKERS];
    char *data = "This is a test string to search for the substring \"the\". ";
    int data_size = strlen(data);
    int i;

    for(i = 0; i < NUM_WORKERS; i++) {
        worker_data[i].id = i + 1;
        worker_data[i].data = data;
        worker_data[i].data_size = data_size;
        pthread_create(&workers[i], NULL, worker_thread, &worker_data[i]);
    }

    for(i = 0; i < NUM_WORKERS; i++) {
        pthread_join(workers[i], NULL);
    }

    return 0;
}