//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORKERS 10
#define MAX_DATA_SIZE 1024
#define MAX_TASKS 1000

typedef struct task {
    char data[MAX_DATA_SIZE];
    size_t data_size;
    unsigned int checksum;
} task_t;

void *worker(void *arg) {
    task_t *task = (task_t *) arg;

    unsigned int checksum = 0;
    for (int i = 0; i < task->data_size; i++) {
        checksum += task->data[i];
    }

    task->checksum = checksum;

    return NULL;
}

int main() {
    pthread_t workers[MAX_WORKERS];
    task_t tasks[MAX_TASKS];

    int num_tasks = 0;
    char input_buffer[MAX_DATA_SIZE];
    while (fgets(input_buffer, MAX_DATA_SIZE, stdin)!= NULL) {
        if (num_tasks >= MAX_TASKS) {
            printf("Error: too many tasks\n");
            exit(1);
        }

        task_t *task = &tasks[num_tasks++];
        task->data_size = strlen(input_buffer);
        strncpy(task->data, input_buffer, MAX_DATA_SIZE);
    }

    for (int i = 0; i < num_tasks; i++) {
        pthread_create(&workers[i % MAX_WORKERS], NULL, worker, &tasks[i]);
    }

    for (int i = 0; i < num_tasks; i++) {
        pthread_join(workers[i % MAX_WORKERS], NULL);
    }

    for (int i = 0; i < num_tasks; i++) {
        printf("Checksum for task %d: %08X\n", i, tasks[i].checksum);
    }

    return 0;
}