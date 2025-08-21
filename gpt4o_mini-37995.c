//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
#include <signal.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50

typedef struct {
    char name[TASK_NAME_LENGTH];
    void (*task_function)(void);
    int interval; // in seconds
    int next_run; // time in seconds since epoch
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t lock;

void add_task(const char *name, void (*func)(void), int interval) {
    pthread_mutex_lock(&lock);
    if (task_count >= MAX_TASKS) {
        printf("Maximum task limit reached.\n");
        pthread_mutex_unlock(&lock);
        return;
    }
    strncpy(task_list[task_count].name, name, TASK_NAME_LENGTH);
    task_list[task_count].task_function = func;
    task_list[task_count].interval = interval;
    task_list[task_count].next_run = time(NULL) + interval;
    task_count++;
    pthread_mutex_unlock(&lock);
}

void list_tasks() {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < task_count; i++) {
        printf("Task: %s, Interval: %d seconds, Next Run: %s", 
               task_list[i].name, task_list[i].interval,
               ctime(&(task_list[i].next_run)));
    }
    pthread_mutex_unlock(&lock);
}

void execute_tasks() {
    while (1) {
        pthread_mutex_lock(&lock);
        int current_time = time(NULL);
        for (int i = 0; i < task_count; i++) {
            if (current_time >= task_list[i].next_run) {
                task_list[i].task_function();
                task_list[i].next_run = current_time + task_list[i].interval;
            }
        }
        pthread_mutex_unlock(&lock);
        sleep(1); // Sleep for a second before checking again
    }
}

void sample_task1() {
    printf("Executing Task 1: Hello from Task 1!\n");
}

void sample_task2() {
    printf("Executing Task 2: Hello from Task 2!\n");
}

void sample_task3() {
    printf("Executing Task 3: This is a sample task 3!\n");
}

void signal_handler(int signal) {
    printf("\nScheduler exiting on signal %d\n", signal);
    exit(0);
}

int main() {
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    pthread_mutex_init(&lock, NULL);

    add_task("Task 1", sample_task1, 3); // Run every 3 seconds
    add_task("Task 2", sample_task2, 5); // Run every 5 seconds
    add_task("Task 3", sample_task3, 7); // Run every 7 seconds

    printf("Task Scheduler started:\n");
    list_tasks();

    execute_tasks(); // Start the task execution loop

    pthread_mutex_destroy(&lock);
    return 0;
}