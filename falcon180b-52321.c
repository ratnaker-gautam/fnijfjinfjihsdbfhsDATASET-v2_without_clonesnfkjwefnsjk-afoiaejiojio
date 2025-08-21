//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_TASKS 10
#define STACK_SIZE 1024

typedef struct task {
    void (*func)(void *);
    void *arg;
    struct task *next;
} task_t;

task_t *task_list = NULL;
pthread_t threads[MAX_TASKS];

void add_task(void (*func)(void *), void *arg) {
    task_t *new_task = (task_t *) malloc(sizeof(task_t));
    if (new_task == NULL) {
        printf("Error: Out of memory\n");
        exit(1);
    }

    new_task->func = func;
    new_task->arg = arg;
    new_task->next = NULL;

    if (task_list == NULL) {
        task_list = new_task;
    } else {
        task_t *temp = task_list;
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        temp->next = new_task;
    }
}

void *thread_func(void *arg) {
    task_t *task = (task_t *) arg;
    while (task!= NULL) {
        task->func(task->arg);
        task = task->next;
    }
    return NULL;
}

int main() {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        pthread_create(&threads[i], NULL, thread_func, NULL);
    }

    while (1) {
        printf("Enter task function and argument (or type 'exit' to quit): ");
        char input[1024];
        scanf("%s", input);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        void (*func)(void *) = NULL;
        void *arg = NULL;
        sscanf(input, "%p %p", &func, &arg);
        add_task(func, arg);
    }

    for (i = 0; i < MAX_TASKS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}