//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50

typedef struct {
    char name[TASK_NAME_LENGTH];
    int interval; // in seconds
    int priority; // lower number means higher priority
    void (*task_function)();
    int is_running;
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t task_mutex;

void add_task(const char *name, int interval, int priority, void (*task_function)()) {
    pthread_mutex_lock(&task_mutex);
    if (task_count >= MAX_TASKS) {
        printf("Task limit reached. Cannot add more tasks.\n");
        pthread_mutex_unlock(&task_mutex);
        return;
    }
    strcpy(task_list[task_count].name, name);
    task_list[task_count].interval = interval;
    task_list[task_count].priority = priority;
    task_list[task_count].task_function = task_function;
    task_list[task_count].is_running = 0;
    task_count++;
    pthread_mutex_unlock(&task_mutex);
}

void* run_task(void* task_ptr) {
    Task* task = (Task*)task_ptr;
    printf("Task '%s' is starting...\n", task->name);
    
    while (task->is_running) {
        sleep(task->interval);
        task->task_function();
    }
    
    printf("Task '%s' has stopped.\n", task->name);
    return NULL;
}

void start_task(int index) {
    pthread_mutex_lock(&task_mutex);
    if (index < 0 || index >= task_count) {
        pthread_mutex_unlock(&task_mutex);
        return;
    }
    
    Task* task = &task_list[index];
    task->is_running = 1;
    pthread_t thread;
    pthread_create(&thread, NULL, run_task, (void*)task);
    pthread_detach(thread);
    
    pthread_mutex_unlock(&task_mutex);
}

void stop_task(int index) {
    pthread_mutex_lock(&task_mutex);
    if (index < 0 || index >= task_count) {
        pthread_mutex_unlock(&task_mutex);
        return;
    }
    
    task_list[index].is_running = 0;
    pthread_mutex_unlock(&task_mutex);
}

void print_tasks() {
    pthread_mutex_lock(&task_mutex);
    printf("List of Tasks:\n");
    for (int i = 0; i < task_count; i++) {
        printf("Task %d: %s, Interval: %d seconds, Priority: %d\n", 
                i, task_list[i].name, task_list[i].interval, task_list[i].priority);
    }
    pthread_mutex_unlock(&task_mutex);
}

// Example tasks
void example_task_1() {
    printf("Executing Example Task 1\n");
}

void example_task_2() {
    printf("Executing Example Task 2\n");
}

void example_task_3() {
    printf("Executing Example Task 3\n");
}

int main() {
    pthread_mutex_init(&task_mutex, NULL);
    
    add_task("Example Task 1", 5, 1, example_task_1);
    add_task("Example Task 2", 3, 2, example_task_2);
    add_task("Example Task 3", 2, 3, example_task_3);
    
    print_tasks();
    
    // Start the tasks
    for (int i = 0; i < task_count; i++) {
        start_task(i);
    }
    
    // Let the tasks run for 20 seconds
    sleep(20);
    
    // Stop the tasks
    for (int i = 0; i < task_count; i++) {
        stop_task(i);
    }
    
    // Cleanup
    pthread_mutex_destroy(&task_mutex);
    
    return 0;
}