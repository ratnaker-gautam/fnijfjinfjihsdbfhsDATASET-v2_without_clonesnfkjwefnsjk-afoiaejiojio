//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_TASKS 10
#define MAX_PRIORITY 100

typedef struct task {
    int id;
    int priority;
    int status;
    pthread_t thread_id;
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;
int task_queue[MAX_TASKS];

void *execute_task(void *param) {
    int task_id = *(int *) param;
    printf("Executing task %d...\n", task_id);
    sleep(1);
    tasks[task_id].status = 1;
    printf("Task %d completed.\n", task_id);
    pthread_exit(0);
}

void add_task(int id, int priority) {
    if (task_count >= MAX_TASKS) {
        printf("Task scheduler is full.\n");
        return;
    }
    tasks[task_count].id = id;
    tasks[task_count].priority = priority;
    tasks[task_count].status = 0;
    task_count++;
}

void schedule_tasks() {
    int i, j;
    for (i = 0; i < task_count; i++) {
        tasks[i].status = 0;
    }
    for (i = 0; i < task_count; i++) {
        for (j = i + 1; j < task_count; j++) {
            if (tasks[i].priority > tasks[j].priority) {
                int temp_id = tasks[i].id;
                tasks[i].id = tasks[j].id;
                tasks[j].id = temp_id;
                int temp_priority = tasks[i].priority;
                tasks[i].priority = tasks[j].priority;
                tasks[j].priority = temp_priority;
            }
        }
        task_queue[i] = i;
    }
    for (i = 0; i < task_count; i++) {
        printf("Task %d has priority %d\n", tasks[i].id, tasks[i].priority);
    }
    for (i = 0; i < task_count; i++) {
        pthread_create(&tasks[i].thread_id, NULL, execute_task, &i);
        printf("Task %d scheduled.\n", tasks[i].id);
    }
}

int main() {
    int i;
    for (i = 0; i < MAX_TASKS; i++) {
        add_task(i, i * 10);
    }
    schedule_tasks();
    for (i = 0; i < MAX_TASKS; i++) {
        pthread_join(tasks[i].thread_id, NULL);
    }
    return 0;
}