//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10

struct task {
    int id;
    int priority;
    int period;
    int burst;
    int current_burst;
};

void *task_runner(void *param) {
    struct task *task = (struct task *) param;
    int i;

    for (i = 0; i < task->burst; i++) {
        printf("Task %d is running...\n", task->id);
        sleep(1);
    }

    task->current_burst = 0;
    return NULL;
}

int compare_tasks(const void *a, const void *b) {
    struct task *task1 = (struct task *) a;
    struct task *task2 = (struct task *) b;

    if (task1->priority > task2->priority)
        return 1;
    else if (task1->priority < task2->priority)
        return -1;
    else
        return 0;
}

int main() {
    int i, j;
    pthread_t threads[MAX_TASKS];
    struct task tasks[MAX_TASKS];

    srand(time(NULL));

    for (i = 0; i < MAX_TASKS; i++) {
        tasks[i].id = i + 1;
        tasks[i].priority = rand() % 10 + 1;
        tasks[i].period = rand() % 10 + 1;
        tasks[i].burst = rand() % 10 + 1;
        tasks[i].current_burst = 0;
    }

    qsort(tasks, MAX_TASKS, sizeof(struct task), compare_tasks);

    for (i = 0; i < MAX_TASKS; i++) {
        printf("Task %d has priority %d, period %d and burst %d\n", tasks[i].id, tasks[i].priority, tasks[i].period, tasks[i].burst);
    }

    for (i = 0; i < MAX_TASKS; i++) {
        pthread_create(&threads[i], NULL, task_runner, (void *) &tasks[i]);
    }

    for (i = 0; i < MAX_TASKS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}