//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_TASKS 100
#define TASK_DESC_LEN 256

typedef struct {
    char description[TASK_DESC_LEN];
    int interval; // in seconds
    time_t next_execution;
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;

void add_task(const char *description, int interval) {
    if (task_count >= MAX_TASKS) {
        printf("Task list is full!\n");
        return;
    }
    
    strncpy(task_list[task_count].description, description, TASK_DESC_LEN - 1);
    task_list[task_count].interval = interval;
    task_list[task_count].next_execution = time(NULL) + interval; // Schedule for now + interval
    task_count++;
    printf("Added task: %s (Every %d seconds)\n", description, interval);
}

void remove_task(int index) {
    if (index < 0 || index >= task_count) {
        printf("Invalid task index!\n");
        return;
    }
    
    for (int i = index; i < task_count - 1; i++) {
        task_list[i] = task_list[i + 1];
    }
    task_count--;
    printf("Removed task at index %d\n", index);
}

void display_tasks() {
    printf("Scheduled Tasks:\n");
    for (int i = 0; i < task_count; i++) {
        printf("[%d] %s (Next execution: %s)", i, task_list[i].description, ctime(&task_list[i].next_execution));
    }
}

void execute_tasks() {
    time_t current_time = time(NULL);
    for (int i = 0; i < task_count; i++) {
        if (current_time >= task_list[i].next_execution) {
            printf("Executing task: %s\n", task_list[i].description);
            task_list[i].next_execution = current_time + task_list[i].interval; // Reschedule
        }
    }
}

int main() {
    char command[32];
    char description[TASK_DESC_LEN];
    int interval, index;

    while (1) {
        printf("Enter a command (add, remove, display, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "add") == 0) {
            printf("Enter task description: ");
            fgets(description, sizeof(description), stdin);
            description[strcspn(description, "\n")] = 0; // Remove newline character
            
            printf("Enter task interval (in seconds): ");
            scanf("%d", &interval);
            getchar(); // Clear the newline from input buffer
            
            add_task(description, interval);
        } else if (strcmp(command, "remove") == 0) {
            printf("Enter task index to remove: ");
            scanf("%d", &index);
            getchar(); // Clear the newline from input buffer
            
            remove_task(index);
        } else if (strcmp(command, "display") == 0) {
            display_tasks();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting program.\n");
            break;
        } else {
            printf("Invalid command! Please use add, remove, display, or exit.\n");
        }

        execute_tasks(); // Run tasks that are due
        sleep(1); // Sleep for a while to prevent tight looping
    }

    return 0;
}