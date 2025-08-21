//Falcon2-11B DATASET v1.0 Category: Task Scheduler ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10
#define MAX_TASK_NAME_LEN 20

struct task {
    char name[MAX_TASK_NAME_LEN];
    void (*function)(void*);
    void *args;
};

void *task_thread(void *task_ptr) {
    struct task *task = (struct task*)task_ptr;
    task->function(task->args);
    free(task);
    return NULL;
}

void add_task(char *name, void (*function)(void*), void *args) {
    struct task *new_task = malloc(sizeof(struct task));
    if (new_task == NULL) {
        fprintf(stderr, "Failed to allocate memory for new task\n");
        exit(1);
    }
    strncpy(new_task->name, name, MAX_TASK_NAME_LEN - 1);
    new_task->function = function;
    new_task->args = args;
    pthread_t thread;
    if (pthread_create(&thread, NULL, task_thread, (void*)new_task)!= 0) {
        fprintf(stderr, "Failed to create thread for task\n");
        exit(1);
    }
}

int main() {
    struct task tasks[MAX_TASKS];
    int num_tasks = 0;
    srand(time(NULL));
    while (num_tasks < MAX_TASKS) {
        char task_name[MAX_TASK_NAME_LEN];
        snprintf(task_name, MAX_TASK_NAME_LEN, "Task %d", num_tasks + 1);
        add_task(task_name, NULL, NULL);
        num_tasks++;
    }
    for (int i = 0; i < num_tasks; i++) {
        add_task(tasks[i].name, tasks[i].function, tasks[i].args);
    }
    pthread_t threads[num_tasks];
    for (int i = 0; i < num_tasks; i++) {
        if (pthread_create(&threads[i], NULL, task_thread, (void*)&tasks[i])!= 0) {
            fprintf(stderr, "Failed to create thread for task\n");
            exit(1);
        }
    }
    for (int i = 0; i < num_tasks; i++) {
        if (pthread_join(threads[i], NULL)!= 0) {
            fprintf(stderr, "Failed to join thread for task\n");
            exit(1);
        }
    }
    return 0;
}