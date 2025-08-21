//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 5
#define STACK_SIZE (1024 * 1024)

struct task {
    int id;
    int priority;
    int period;
    int deadline;
    int burst_time;
    int remaining_time;
};

void *runner(void *arg) {
    struct task *task = (struct task *) arg;
    int i;

    for (i = 0; i < task->burst_time; i++) {
        printf("Task %d is running...\n", task->id);
        sleep(1);
    }

    return NULL;
}

int compare_tasks(const void *a, const void *b) {
    const struct task *task_a = (const struct task *) a;
    const struct task *task_b = (const struct task *) b;

    if (task_a->priority > task_b->priority)
        return -1;
    else if (task_a->priority < task_b->priority)
        return 1;
    else
        return 0;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct task tasks[NUM_THREADS];
    int i, j;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        tasks[i].id = i + 1;
        tasks[i].priority = rand() % 10 + 1;
        tasks[i].period = rand() % 50 + 1;
        tasks[i].deadline = tasks[i].period;
        tasks[i].burst_time = rand() % 20 + 1;
        tasks[i].remaining_time = tasks[i].burst_time;
    }

    qsort(tasks, NUM_THREADS, sizeof(struct task), compare_tasks);

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, (void *) &tasks[i]);
        printf("Task %d created with priority %d\n", tasks[i].id, tasks[i].priority);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}