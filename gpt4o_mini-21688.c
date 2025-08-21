//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define MAX_NAME_LENGTH 50
#define TASK_PERIOD 1 // in seconds

typedef struct {
    char name[MAX_NAME_LENGTH];
    int period; // in seconds
    void (*task_function)(void);
    int is_running;
} Task;

Task task_queue[MAX_TASKS];
int task_count = 0;
pthread_mutex_t queue_mutex;

void print_time() {
    time_t now;
    time(&now);
    printf("Current Time: %s", ctime(&now));
}

void example_task_1() {
    printf("Executing Task 1\n");
    print_time();
}

void example_task_2() {
    printf("Executing Task 2\n");
    print_time();
}

void add_task(const char *name, int period, void (*task_function)(void)) {
    pthread_mutex_lock(&queue_mutex);
    
    if (task_count < MAX_TASKS) {
        strncpy(task_queue[task_count].name, name, MAX_NAME_LENGTH);
        task_queue[task_count].period = period;
        task_queue[task_count].task_function = task_function;
        task_queue[task_count].is_running = 1;
        task_count++;
        printf("Added task: %s with period: %d seconds\n", name, period);
    } else {
        printf("Task queue is full! Cannot add task: %s\n", name);
    }

    pthread_mutex_unlock(&queue_mutex);
}

void remove_task(const char *name) {
    pthread_mutex_lock(&queue_mutex);
    
    for (int i = 0; i < task_count; i++) {
        if (strcmp(task_queue[i].name, name) == 0) {
            printf("Removing task: %s\n", name);
            for (int j = i; j < task_count - 1; j++) {
                task_queue[j] = task_queue[j + 1];
            }
            task_count--;
            break;
        }
    }

    pthread_mutex_unlock(&queue_mutex);
}

void *task_scheduler(void *arg) {
    while (1) {
        for (int i = 0; i < task_count; i++) {
            if (task_queue[i].is_running) {
                task_queue[i].task_function();
            }
        }
        sleep(TASK_PERIOD);
    }
    return NULL;
}

int main() {
    pthread_t scheduler_thread;
    pthread_mutex_init(&queue_mutex, NULL);
    
    add_task("Task 1", 1, example_task_1);
    add_task("Task 2", 2, example_task_2);

    if (pthread_create(&scheduler_thread, NULL, task_scheduler, NULL) != 0) {
        fprintf(stderr, "Error creating scheduler thread\n");
        return 1;
    }

    printf("Task Scheduler started. Press 'q' to quit.\n");

    char input;
    while (1) {
        input = getchar();
        if (input == 'q') {
            break;
        }
    }
    
    // Clean up
    pthread_mutex_lock(&queue_mutex);
    for (int i = 0; i < task_count; i++) {
        task_queue[i].is_running = 0;
    }
    pthread_mutex_unlock(&queue_mutex);
    
    pthread_join(scheduler_thread, NULL);
    pthread_mutex_destroy(&queue_mutex);

    printf("Task Scheduler shutdown.\n");

    return 0;
}