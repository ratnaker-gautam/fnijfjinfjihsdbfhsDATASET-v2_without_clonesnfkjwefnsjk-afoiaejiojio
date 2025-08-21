//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_VALUES 1000
#define MAX_NUM_THREADS 10

typedef struct {
    int value;
    int thread_id;
} Data;

Data data_list[MAX_NUM_VALUES];
pthread_mutex_t mutex;
int num_threads;

void *thread_function(void *arg) {
    int thread_id = *((int*)arg);
    int i;
    for (i = 0; i < MAX_NUM_VALUES; i++) {
        pthread_mutex_lock(&mutex);
        data_list[i].thread_id = thread_id;
        data_list[i].value = rand() % 100;
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    int i;
    int num_values;
    pthread_t threads[MAX_NUM_THREADS];
    int thread_ids[MAX_NUM_THREADS];
    srand(time(NULL));
    printf("Enter the number of values to generate: ");
    scanf("%d", &num_values);
    if (num_values > MAX_NUM_VALUES) {
        printf("Error: Number of values cannot exceed %d\n", MAX_NUM_VALUES);
        return 1;
    }
    num_threads = num_values / MAX_NUM_VALUES;
    for (i = 0; i < num_threads; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_function, &thread_ids[i]);
    }
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
    printf("Generated values:\n");
    for (i = 0; i < num_values; i++) {
        printf("%d by thread %d\n", data_list[i].value, data_list[i].thread_id);
    }
    return 0;
}