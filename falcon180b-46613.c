//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: beginner-friendly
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
pthread_t thread_id[MAX_TASKS];
int task_count = 0;

void add_task(void (*func)(void *), void *arg) {
    task_t *new_task = malloc(sizeof(task_t));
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
        task_t *curr_task = task_list;
        while (curr_task->next!= NULL) {
            curr_task = curr_task->next;
        }
        curr_task->next = new_task;
    }

    task_count++;
}

void *task_runner(void *arg) {
    task_t *curr_task = task_list;

    while (curr_task!= NULL) {
        curr_task->func(curr_task->arg);
        curr_task = curr_task->next;
    }

    return NULL;
}

int main() {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        pthread_create(&thread_id[i], NULL, task_runner, NULL);
    }

    int choice;
    while (1) {
        printf("1. Add task\n2. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter function: ");
                void (*func)(void *) = malloc(sizeof(void (*)(void *)));
                scanf("%p", &func);

                printf("Enter argument: ");
                void *arg = malloc(STACK_SIZE);
                scanf("%p", &arg);

                (*func)(arg);
                add_task(func, arg);
                break;

            case 2:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}