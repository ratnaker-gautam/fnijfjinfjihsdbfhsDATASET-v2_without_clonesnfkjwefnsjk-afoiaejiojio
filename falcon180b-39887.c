//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_TASKS 10
#define STACK_SIZE 1024

struct task {
    void (*func)(void *arg);
    void *arg;
    int priority;
};

void *task_thread(void *arg) {
    struct task *t = (struct task *) arg;
    t->func(t->arg);
    return NULL;
}

int task_compare(const void *a, const void *b) {
    struct task *t1 = (struct task *) a;
    struct task *t2 = (struct task *) b;
    if (t1->priority > t2->priority)
        return -1;
    else if (t1->priority < t2->priority)
        return 1;
    else
        return 0;
}

void task_scheduler() {
    int i, j;
    struct task task_queue[MAX_TASKS];
    for (i = 0; i < MAX_TASKS; i++) {
        task_queue[i].func = NULL;
        task_queue[i].arg = NULL;
        task_queue[i].priority = 0;
    }

    while (1) {
        printf("Enter task function and argument (or 'quit'): ");
        scanf("%s", task_queue[0].func);
        if (strcmp(task_queue[0].func, "quit") == 0)
            break;
        printf("Enter task argument: ");
        scanf("%p", &task_queue[0].arg);
        printf("Enter task priority (0-10): ");
        scanf("%d", &task_queue[0].priority);

        for (i = 0; i < MAX_TASKS - 1; i++) {
            for (j = 0; j < MAX_TASKS - i - 1; j++) {
                if (task_compare(&task_queue[j], &task_queue[j + 1]) > 0) {
                    struct task temp = task_queue[j];
                    task_queue[j] = task_queue[j + 1];
                    task_queue[j + 1] = temp;
                }
            }
        }

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, task_thread, &task_queue[0]);
        pthread_join(thread_id, NULL);
    }
}

int main() {
    task_scheduler();
    return 0;
}