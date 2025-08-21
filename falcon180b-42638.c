//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_TASKS 10
#define STACK_SIZE 1024

typedef struct task {
    void (*func)(void *arg);
    void *arg;
    struct task *next;
} Task;

Task *task_list = NULL;
pthread_t threads[MAX_TASKS];
int task_count = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void execute_tasks() {
    while (1) {
        pthread_mutex_lock(&lock);
        if (task_list == NULL) {
            pthread_mutex_unlock(&lock);
            break;
        }
        Task *task = task_list;
        task_list = task_list->next;
        pthread_mutex_unlock(&lock);

        task->func(task->arg);
        free(task);
    }
}

void add_task(void (*func)(void *arg), void *arg) {
    pthread_mutex_lock(&lock);
    if (task_count >= MAX_TASKS) {
        printf("Error: Task limit reached\n");
        pthread_mutex_unlock(&lock);
        return;
    }

    Task *task = malloc(sizeof(Task));
    if (task == NULL) {
        printf("Error: Memory allocation failed\n");
        pthread_mutex_unlock(&lock);
        return;
    }

    task->func = func;
    task->arg = arg;
    task->next = NULL;

    if (task_list == NULL) {
        task_list = task;
    } else {
        Task *prev = task_list;
        while (prev->next!= NULL) {
            prev = prev->next;
        }
        prev->next = task;
    }

    task_count++;
    pthread_mutex_unlock(&lock);
}

int main() {
    for (int i = 0; i < MAX_TASKS; i++) {
        pthread_create(&threads[i], NULL, execute_tasks, NULL);
    }

    add_task(printf, "Hello World!");
    add_task(printf, "Task Scheduler rocks!");
    add_task(printf, "I'm excited to be here!");

    for (int i = 0; i < MAX_TASKS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}