//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10
#define MAX_TASK_NAME_LENGTH 50
#define MAX_COMMAND_LENGTH 100

typedef struct {
    char name[MAX_TASK_NAME_LENGTH];
    char command[MAX_COMMAND_LENGTH];
    int delay; // Delay in seconds before execution
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int task_count;
} TaskList;

TaskList task_list;

void *execute_task(void *arg) {
    Task *task = (Task *)arg;
    sleep(task->delay);
    printf("Executing Task: %s\n", task->name);
    system(task->command);
    printf("Completed Task: %s\n\n", task->name);
    return NULL;
}

void add_task(const char *name, const char *command, int delay) {
    if (task_list.task_count >= MAX_TASKS) {
        printf("Task list is full! Can't add more tasks.\n");
        return;
    }
    Task new_task;
    strncpy(new_task.name, name, MAX_TASK_NAME_LENGTH);
    strncpy(new_task.command, command, MAX_COMMAND_LENGTH);
    new_task.delay = delay;

    task_list.tasks[task_list.task_count++] = new_task;
    printf("Added Task: %s with delay %d seconds.\n", name, delay);
}

void display_tasks() {
    printf("Current Scheduled Tasks:\n");
    for (int i = 0; i < task_list.task_count; i++) {
        printf("Task %d: %s (Command: %s, Delay: %d seconds)\n", 
                i + 1, 
                task_list.tasks[i].name, 
                task_list.tasks[i].command, 
                task_list.tasks[i].delay);
    }
}

void run_tasks() {
    pthread_t threads[MAX_TASKS];
    
    for (int i = 0; i < task_list.task_count; i++) {
        if (pthread_create(&threads[i], NULL, execute_task, (void*)&task_list.tasks[i]) != 0) {
            printf("Error creating thread for task: %s\n", task_list.tasks[i].name);
        }
    }

    for (int i = 0; i < task_list.task_count; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    task_list.task_count = 0;

    printf("Welcome to the Happy Task Scheduler!\n");
    add_task("Say Hello", "echo 'Hello, World!'", 2);
    add_task("List Files", "ls -l", 5);
    add_task("Current Time", "date", 3);
    add_task("Show Calendar", "cal", 4);
    
    display_tasks();
    
    printf("All tasks are set! Let's go!\n\n");
    run_tasks();
    
    printf("All tasks completed! Have a nice day!\n");
    return 0;
}