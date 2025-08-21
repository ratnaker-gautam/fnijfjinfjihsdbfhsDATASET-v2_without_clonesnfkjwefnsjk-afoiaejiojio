//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <errno.h>

#define MAX_TASKS 10
#define MAX_CMD_LENGTH 256

typedef struct {
    char command[MAX_CMD_LENGTH];
    time_t schedule_time;
    int is_active;
} Task;

Task task_list[MAX_TASKS];

void sigint_handler(int sig) {
    printf("\nExiting Task Scheduler. Goodbye!\n");
    exit(0);
}

void add_task(char *command, int seconds) {
    for (int i = 0; i < MAX_TASKS; i++) {
        if (!task_list[i].is_active) {
            strncpy(task_list[i].command, command, MAX_CMD_LENGTH);
            task_list[i].schedule_time = time(NULL) + seconds;
            task_list[i].is_active = 1;
            printf("Task added: '%s' will run in %d seconds.\n", command, seconds);
            return;
        }
    }
    printf("Cannot add task, task list is full.\n");
}

void remove_task(int index) {
    if (index >= 0 && index < MAX_TASKS && task_list[index].is_active) {
        task_list[index].is_active = 0;
        printf("Task '%s' removed from the scheduler.\n", task_list[index].command);
    } else {
        printf("No active task exists at index %d.\n", index);
    }
}

void execute_task(int index) {
    if (index >= 0 && index < MAX_TASKS && task_list[index].is_active) {
        printf("Executing task: %s\n", task_list[index].command);
        system(task_list[index].command);
        remove_task(index);
    }
}

void task_scheduler() {
    while (1) {
        time_t current_time = time(NULL);
        for (int i = 0; i < MAX_TASKS; i++) {
            if (task_list[i].is_active && current_time >= task_list[i].schedule_time) {
                execute_task(i);
            }
        }
        sleep(1);  // Check every second
    }
}

void display_tasks() {
    printf("Current Tasks:\n");
    for (int i = 0; i < MAX_TASKS; i++) {
        if (task_list[i].is_active) {
            printf("[%d] %s (Scheduled for %.2f seconds)\n", i,
                   task_list[i].command, difftime(task_list[i].schedule_time, time(NULL)));
        }
    }
}

int main() {
    signal(SIGINT, sigint_handler);
    memset(task_list, 0, sizeof(task_list));  // Initialize the task list

    printf("Welcome to the Imaginative Task Scheduler!\n");
    
    while (1) {
        char command[MAX_CMD_LENGTH];
        int seconds = 0, index = 0;
        
        printf("\nEnter command (add/remove/display) or 'exit' to quit: ");
        fgets(command, MAX_CMD_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0;  // Remove trailing newline
        
        if (strcmp(command, "exit") == 0) {
            printf("Exiting Task Scheduler. Goodbye!\n");
            break;
        }
        else if (strcmp(command, "display") == 0) {
            display_tasks();
        }
        else if (strncmp(command, "add ", 4) == 0) {
            char *cmd = command + 4;  // Skip "add "
            printf("Enter time in seconds for the task: ");
            scanf("%d", &seconds);
            getchar(); // Consume the newline after input
            add_task(cmd, seconds);
        }
        else if (strncmp(command, "remove ", 7) == 0) {
            index = atoi(command + 7);  // Grab the index to remove
            remove_task(index);
        }
        else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}