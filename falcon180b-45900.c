//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define MAX_TASKS 10
#define MAX_PRIORITY 10

int task_count = 0;
int task_queue[MAX_TASKS];
int task_priority[MAX_TASKS];
int task_status[MAX_TASKS];

sem_t mutex;
sem_t task_ready;
sem_t task_complete;

void task_scheduler() {
    int highest_priority = 0;
    int highest_task_index = 0;

    while (1) {
        sem_wait(&task_ready);
        sem_wait(&mutex);

        for (int i = 0; i < task_count; i++) {
            if (task_status[i] == 0 && task_priority[i] > highest_priority) {
                highest_priority = task_priority[i];
                highest_task_index = i;
            }
        }

        if (highest_task_index!= -1) {
            task_status[highest_task_index] = 1;
            printf("Task %d with priority %d is being executed\n", highest_task_index, task_priority[highest_task_index]);
        } else {
            printf("No task found with priority greater than 0\n");
        }

        sem_post(&mutex);
        sleep(1);
    }
}

void add_task(int priority, int task_id) {
    sem_wait(&mutex);

    if (task_count < MAX_TASKS) {
        task_queue[task_count] = task_id;
        task_priority[task_count] = priority;
        task_status[task_count] = 0;
        task_count++;

        printf("Task %d added with priority %d\n", task_id, priority);
    } else {
        printf("Cannot add task. Task queue is full.\n");
    }

    sem_post(&mutex);
}

int main() {
    int i;

    sem_init(&mutex, 0, 1);
    sem_init(&task_ready, 0, 0);
    sem_init(&task_complete, 0, MAX_TASKS);

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, task_scheduler, NULL);

    for (i = 0; i < MAX_TASKS; i++) {
        add_task(i, i);
    }

    sleep(10);

    for (i = 0; i < MAX_TASKS; i++) {
        sem_post(&task_complete);
    }

    sleep(5);

    return 0;
}