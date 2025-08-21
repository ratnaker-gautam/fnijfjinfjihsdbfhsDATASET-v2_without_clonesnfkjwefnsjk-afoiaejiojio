//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50

typedef struct {
    char name[TASK_NAME_LENGTH];
    void (*task)(void);
    int interval; // In seconds
    int active; // 1 for active, 0 for inactive
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;

void add_task(const char *name, void (*task_func)(void), int interval) {
    if (task_count >= MAX_TASKS) {
        printf("Error: Maximum task limit reached.\n");
        return;
    }

    strcpy(task_list[task_count].name, name);
    task_list[task_count].task = task_func;
    task_list[task_count].interval = interval;
    task_list[task_count].active = 1;
    task_count++;
    printf("Added task: %s\n", name);
}

void remove_task(const char *name) {
    for (int i = 0; i < task_count; i++) {
        if (strcmp(task_list[i].name, name) == 0) {
            task_list[i] = task_list[task_count - 1]; // Replace with the last task
            task_count--;
            printf("Removed task: %s\n", name);
            return;
        }
    }
    printf("Error: Task '%s' not found.\n", name);
}

void *scheduler_thread(void *arg) {
    while (1) {
        for (int i = 0; i < task_count; i++) {
            if (task_list[i].active) {
                task_list[i].task();
                sleep(task_list[i].interval);
            }
        }
    }
    return NULL;
}

void print_time() {
    time_t now;
    time(&now);
    printf("Current time: %s", ctime(&now));
}

void hello_task() {
    printf("Hello from task!\n");
    print_time();
}

void goodbye_task() {
    printf("Goodbye from task!\n");
    print_time();
}

void start_scheduler() {
    pthread_t scheduler_tid;
    if (pthread_create(&scheduler_tid, NULL, scheduler_thread, NULL) != 0) {
        printf("Error: Failed to create scheduler thread.\n");
        exit(1);
    }
    pthread_detach(scheduler_tid);
}

int main() {
    printf("Simple Task Scheduler Example\n");

    add_task("HelloTask", hello_task, 3); // Run every 3 seconds
    add_task("GoodbyeTask", goodbye_task, 5); // Run every 5 seconds
    
    start_scheduler();

    char command[50];
    while (1) {
        printf("Enter command (add/remove/exit): ");
        scanf("%s", command);
        
        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "remove") == 0) {
            char task_name[TASK_NAME_LENGTH];
            printf("Enter task name to remove: ");
            scanf("%s", task_name);
            remove_task(task_name);
        } else if (strcmp(command, "add") == 0) {
            char task_name[TASK_NAME_LENGTH];
            printf("Enter new task name: ");
            scanf("%s", task_name);
            printf("Enter interval (in seconds): ");
            int interval;
            scanf("%d", &interval);
            add_task(task_name, hello_task, interval); // Using hello_task as an example
        } else {
            printf("Invalid command. Use add/remove/exit.\n");
        }
    }

    // Clean up and exit
    printf("Exiting task scheduler.\n");
    return 0;
}