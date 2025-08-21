//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_TASKS 10
#define STACK_SIZE 1024

typedef struct task {
    void (*func)(void *arg);
    void *arg;
    struct task *next;
} Task;

typedef struct {
    Task *tasks[MAX_TASKS];
    int num_tasks;
    pthread_t threads[MAX_TASKS];
} TaskScheduler;

void task_scheduler_init(TaskScheduler *sched) {
    sched->num_tasks = 0;
    for (int i = 0; i < MAX_TASKS; i++) {
        sched->tasks[i] = NULL;
        sched->threads[i] = 0;
    }
}

void task_scheduler_add_task(TaskScheduler *sched, void (*func)(void *arg), void *arg) {
    Task *task = malloc(sizeof(Task));
    task->func = func;
    task->arg = arg;
    task->next = NULL;

    if (sched->num_tasks >= MAX_TASKS) {
        printf("Task scheduler is full.\n");
        return;
    }

    if (sched->num_tasks == 0) {
        sched->tasks[0] = task;
    } else {
        Task *last_task = sched->tasks[sched->num_tasks - 1];
        last_task->next = task;
    }

    sched->num_tasks++;
}

void *task_thread(void *arg) {
    TaskScheduler *sched = arg;
    while (1) {
        pthread_mutex_lock(&sched->tasks[0]->func);
        Task *task = sched->tasks[0];
        sched->tasks[0] = task->next;
        pthread_mutex_unlock(&task->func);

        if (task->func!= NULL) {
            task->func(task->arg);
            free(task);
        }

        if (sched->num_tasks > 0) {
            sched->tasks[0] = sched->tasks[sched->num_tasks - 1];
            sched->num_tasks--;
            for (int i = 0; i < sched->num_tasks; i++) {
                sched->tasks[i]->next = NULL;
            }
        } else {
            pthread_exit(0);
        }
    }
}

int main() {
    TaskScheduler sched;
    task_scheduler_init(&sched);

    task_scheduler_add_task(&sched, (void (*)(void *))printf, "Hello World!\n");
    task_scheduler_add_task(&sched, (void (*)(void *))printf, "Task Scheduler Example\n");

    for (int i = 0; i < sched.num_tasks; i++) {
        pthread_create(&sched.threads[i], NULL, task_thread, &sched);
    }

    for (int i = 0; i < sched.num_tasks; i++) {
        pthread_join(sched.threads[i], NULL);
    }

    return 0;
}