//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_SIZE 50

typedef struct {
    char name[TASK_NAME_SIZE];
    int interval; // interval in seconds
    int duration; // duration in seconds
    void (*task_function)(const char* name);
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void sample_task(const char* name) {
    printf("Executing task: %s\n", name);
}

void add_task(const char* name, int interval, int duration, void (*task_function)(const char*)) {
    pthread_mutex_lock(&mutex);
    if (task_count < MAX_TASKS) {
        strncpy(tasks[task_count].name, name, TASK_NAME_SIZE);
        tasks[task_count].interval = interval;
        tasks[task_count].duration = duration;
        tasks[task_count].task_function = task_function;
        task_count++;
    } else {
        printf("Task limit reached, cannot add more tasks.\n");
    }
    pthread_mutex_unlock(&mutex);
}

void* task_runner(void* arg) {
    Task task = *(Task*)arg;
    sleep(task.interval);
    task.task_function(task.name);
    sleep(task.duration);
    return NULL;
}

void start_tasks() {
    pthread_t threads[MAX_TASKS];
    for (int i = 0; i < task_count; i++) {
        pthread_create(&threads[i], NULL, task_runner, (void*)&tasks[i]);
    }
    for (int i = 0; i < task_count; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    printf("Task Scheduler\n");
    
    add_task("Task 1", 1, 3, sample_task);
    add_task("Task 2", 2, 4, sample_task);
    add_task("Task 3", 5, 1, sample_task);
    add_task("Task 4", 3, 2, sample_task);

    printf("Starting scheduled tasks...\n");
    start_tasks();

    printf("All tasks have been executed.\n");
    return 0;
}