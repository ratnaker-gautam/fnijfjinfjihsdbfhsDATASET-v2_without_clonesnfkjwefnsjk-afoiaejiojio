//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50
#define TASK_TIME_LEN 10

typedef struct {
    char name[TASK_NAME_LEN];
    int interval; // in seconds
    int next_run; // in seconds from the epoch
    void (*task_function)(); // Function pointer for task
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;

// Array to hold task threads
pthread_t task_threads[MAX_TASKS];

void add_task(const char *name, int interval, void (*function)()) {
    if (task_count < MAX_TASKS) {
        strncpy(task_list[task_count].name, name, TASK_NAME_LEN);
        task_list[task_count].interval = interval;
        task_list[task_count].next_run = time(NULL) + interval;
        task_list[task_count].task_function = function;
        task_count++;
        printf("Task [%s] added with interval: %d seconds\n", name, interval);
    } else {
        printf("Task list is full, cannot add more tasks!\n");
    }
}

void remove_task(const char *name) {
    for (int i = 0; i < task_count; i++) {
        if (strcmp(task_list[i].name, name) == 0) {
            printf("Removing task [%s]\n", task_list[i].name);
            // Move last task to the removed task's position
            task_list[i] = task_list[task_count - 1];
            task_count--;
            return;
        }
    }
    printf("Task [%s] not found!\n", name);
}

void run_task(Task *task) {
    printf("Running task: %s\n", task->name);
    task->task_function();
    task->next_run = time(NULL) + task->interval; // Set next run time
}

void *task_scheduler(void *arg) {
    while (1) {
        time_t current_time = time(NULL);
        for (int i = 0; i < task_count; i++) {
            if (current_time >= task_list[i].next_run) {
                run_task(&task_list[i]);
            }
        }
        sleep(1); // Sleep for a while to prevent busy waiting
    }
    return NULL;
}

void example_task1() {
    printf("Example Task 1: Current Time: %s", ctime(&(time_t){time(NULL)}));
}

void example_task2() {
    printf("Example Task 2: Current Time: %s", ctime(&(time_t){time(NULL)}));
}

void example_task3() {
    printf("Example Task 3: Current Time: %s", ctime(&(time_t){time(NULL)}));
}

int main() {
    printf("Welcome to the Energetic Task Scheduler!\n");

    add_task("Task 1", 2, example_task1);
    add_task("Task 2", 5, example_task2);
    add_task("Task 3", 10, example_task3);

    // Start the task scheduler in a new thread
    pthread_create(&task_threads[0], NULL, task_scheduler, NULL);

    // Main thread can still perform other operations
    char command[20];

    while (1) {
        printf("Enter a command (add <name> <interval>, remove <name>, exit): ");
        scanf("%s", command);
        if (strcmp(command, "add") == 0) {
            char name[TASK_NAME_LEN];
            int interval;
            scanf("%s %d", name, &interval);
            add_task(name, interval, example_task1); // Using example_task1 for simplicity
        } else if (strcmp(command, "remove") == 0) {
            char name[TASK_NAME_LEN];
            scanf("%s", name);
            remove_task(name);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting Task Scheduler!\n");
            exit(0);
        } else {
            printf("Invalid command. Please try again!\n");
        }
    }
    return 0;
}