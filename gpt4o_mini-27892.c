//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50
#define SLEEP_TIME 1

typedef struct {
    char name[TASK_NAME_LENGTH];
    int interval;
    int execute_count;
    time_t last_executed;
    int active;
    void (*task_func)(void);
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t lock;

void example_task() {
    printf("Executing Example Task: %ld\n", time(NULL));
}

void register_task(const char *name, int interval, void (*func)(void)) {
    pthread_mutex_lock(&lock);
    
    if (task_count >= MAX_TASKS) {
        printf("Max task limit reached. Cannot register more tasks.\n");
        pthread_mutex_unlock(&lock);
        return;
    }

    strcpy(task_list[task_count].name, name);
    task_list[task_count].interval = interval;
    task_list[task_count].execute_count = 0;
    task_list[task_count].last_executed = time(NULL);
    task_list[task_count].active = 1; 
    task_list[task_count].task_func = func;

    printf("Registered Task: %s with interval: %d seconds\n", name, interval);
    task_count++;

    pthread_mutex_unlock(&lock);
}

void *task_scheduler(void *arg) {
    while (1) {
        time_t current_time = time(NULL);
        
        pthread_mutex_lock(&lock);

        for (int i = 0; i < task_count; i++) {
            if (task_list[i].active) {
                if (difftime(current_time, task_list[i].last_executed) >= task_list[i].interval) {
                    task_list[i].task_func();
                    task_list[i].last_executed = current_time;
                    task_list[i].execute_count++;
                }
            }
        }
        
        pthread_mutex_unlock(&lock);
        sleep(SLEEP_TIME);
    }
    return NULL;
}

void signal_handler(int signal) {
    printf("Received signal %d. Exiting gracefully...\n", signal);
    pthread_mutex_lock(&lock);
    for (int i = 0; i < task_count; i++) {
        task_list[i].active = 0;
    }
    pthread_mutex_unlock(&lock);
    exit(0);
}

int main() {
    pthread_t scheduler_thread;
    struct sigaction sa;

    pthread_mutex_init(&lock, NULL);
    
    sa.sa_handler = signal_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);

    register_task("Task 1", 2, example_task);
    register_task("Task 2", 5, example_task);
    register_task("Task 3", 3, example_task);

    if (pthread_create(&scheduler_thread, NULL, task_scheduler, NULL) != 0) {
        fprintf(stderr, "Error creating task scheduler thread.\n");
        return 1;
    }

    printf("Task Scheduler Started. Press Ctrl+C to exit.\n");
    
    pthread_join(scheduler_thread, NULL);
    pthread_mutex_destroy(&lock);
    
    return 0;
}