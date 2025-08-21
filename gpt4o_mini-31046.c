//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include <pthread.h>
#include <signal.h>

#define MAX_TASKS 10
#define MAX_NAME_LENGTH 50

typedef void (*task_func)(void);

typedef struct {
    char name[MAX_NAME_LENGTH];
    time_t start_time;
    int interval; // in seconds
    task_func function;
    int is_running;
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t task_list_mutex;

void* scheduler_thread(void* arg);
void execute_task(Task* task);
void add_task(char* name, int interval, task_func function);
void remove_task(char* name);
void show_tasks();
void sample_task();

int main() {
    srand(time(NULL));
    pthread_mutex_init(&task_list_mutex, NULL);
    
    // Add a few sample tasks
    add_task("Task 1", 5, sample_task);
    add_task("Task 2", 10, sample_task);
    add_task("Task 3", 15, sample_task);

    // Start the scheduler thread
    pthread_t scheduler;
    pthread_create(&scheduler, NULL, scheduler_thread, NULL);

    // Main program loop to display tasks and add/remove if needed
    while (1) {
        char command[100];
        printf("\nScheduler Command Menu:\n");
        printf("1. Show Tasks\n");
        printf("2. Add Task (format: name interval)\n");
        printf("3. Remove Task (name)\n");
        printf("4. Exit\n");
        printf("Enter command: ");
        fgets(command, 100, stdin);

        if (strncmp(command, "Show Tasks", 10) == 0) {
            show_tasks();
        } else if (strncmp(command, "Add Task", 8) == 0) {
            char name[MAX_NAME_LENGTH];
            int interval;
            sscanf(command + 9, "%s %d", name, &interval);
            add_task(name, interval, sample_task);
        } else if (strncmp(command, "Remove Task", 11) == 0) {
            char name[MAX_NAME_LENGTH];
            sscanf(command + 12, "%s", name);
            remove_task(name);
        } else if (strncmp(command, "Exit", 4) == 0) {
            printf("Shutting down scheduler...\n");
            break;
        }
    }

    // Cleanup
    pthread_cancel(scheduler);
    pthread_join(scheduler, NULL);
    pthread_mutex_destroy(&task_list_mutex);
    return 0;
}

void* scheduler_thread(void* arg) {
    while (1) {
        time_t current_time = time(NULL);
        pthread_mutex_lock(&task_list_mutex);
        
        for (int i = 0; i < task_count; i++) {
            Task* task = &task_list[i];
            if (task->is_running && difftime(current_time, task->start_time) >= task->interval) {
                execute_task(task);
                task->start_time = current_time; // Reset the start time
            }
        }

        pthread_mutex_unlock(&task_list_mutex);
        sleep(1);
    }

    return NULL;
}

void execute_task(Task* task) {
    printf("Executing: %s\n", task->name);
    task->function();
}

void add_task(char* name, int interval, task_func function) {
    pthread_mutex_lock(&task_list_mutex);
    if (task_count < MAX_TASKS) {
        Task* new_task = &task_list[task_count++];
        strncpy(new_task->name, name, MAX_NAME_LENGTH);
        new_task->start_time = time(NULL);
        new_task->interval = interval;
        new_task->function = function;
        new_task->is_running = 1; // Mark task as running
        printf("Task added: %s, Interval: %d seconds\n", name, interval);
    } else {
        printf("Max task limit reached!\n");
    }
    pthread_mutex_unlock(&task_list_mutex);
}

void remove_task(char* name) {
    pthread_mutex_lock(&task_list_mutex);
    for (int i = 0; i < task_count; i++) {
        if (strncmp(task_list[i].name, name, MAX_NAME_LENGTH) == 0) {
            // Mark task as not running
            task_list[i].is_running = 0;
            printf("Task removed: %s\n", name);
            break;
        }
    }
    pthread_mutex_unlock(&task_list_mutex);
}

void show_tasks() {
    pthread_mutex_lock(&task_list_mutex);
    for (int i = 0; i < task_count; i++) {
        printf("Task %d: %s, Interval: %d seconds\n", i + 1,
               task_list[i].name, task_list[i].interval);
    }
    pthread_mutex_unlock(&task_list_mutex);
}

void sample_task() {
    printf("Sample task executed!\n");
}