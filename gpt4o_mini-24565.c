//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 30

typedef struct {
    char name[TASK_NAME_LENGTH];
    int interval; // In seconds
    int duration; // In seconds
    time_t next_run;
    pid_t pid;
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;

void execute_task(Task *task) {
    if (task->pid == 0) {  // Check if the task is not already running
        task->pid = fork();
        if (task->pid == -1) {
            perror("Failed to fork");
            return;
        } 
        if (task->pid == 0) {
            // Child process
            printf("Task '%s' is running!\n", task->name);
            sleep(task->duration);
            printf("Task '%s' completed after %d seconds!\n", task->name, task->duration);
            exit(0);  // Exit the child process
        }
    } else {
        printf("Task '%s' is already executing!\n", task->name);
    }
}

void check_tasks() {
    time_t current_time = time(NULL);
    for (int i = 0; i < task_count; i++) {
        if (task_list[i].next_run <= current_time) {
            execute_task(&task_list[i]);
            task_list[i].next_run = current_time + task_list[i].interval;
        }
    }
}

void cleanup_completed_tasks() {
    for (int i = 0; i < task_count; i++) {
        if (task_list[i].pid != 0) {
            int status;
            pid_t result = waitpid(task_list[i].pid, &status, WNOHANG);
            if (result == task_list[i].pid) {
                printf("Cleaned up completed task '%s'\n", task_list[i].name);
                task_list[i].pid = 0;  // Free this task slot
            }
        }
    }
}

void display_tasks() {
    printf("\nCurrent Scheduled Tasks:\n");
    for (int i = 0; i < task_count; i++) {
        printf("Task Name: %s | Interval: %ds | Duration: %ds | Next Run: %s", 
                task_list[i].name, task_list[i].interval, task_list[i].duration,
                ctime(&task_list[i].next_run));
    }
    printf("\n");
}

int add_task(const char *name, int interval, int duration) {
    if (task_count >= MAX_TASKS) {
        printf("Maximum task limit reached! Cannot add more tasks.\n");
        return -1;
    }
    strncpy(task_list[task_count].name, name, TASK_NAME_LENGTH - 1);
    task_list[task_count].interval = interval;
    task_list[task_count].duration = duration;
    task_list[task_count].next_run = time(NULL) + interval;
    task_list[task_count].pid = 0; // Not running yet
    task_count++;
    printf("Added task '%s' with interval %ds and duration %ds\n", name, interval, duration);
    return 0;
}

void signal_handler(int signal) {
    printf("\nScheduler is shutting down gracefully...\n");
    for (int i = 0; i < task_count; ++i) {
        if (task_list[i].pid != 0) {
            kill(task_list[i].pid, SIGTERM); // Terminate child tasks
            waitpid(task_list[i].pid, NULL, 0); // Clean up
        }
    }
    exit(0);
}

int main() {
    signal(SIGINT, signal_handler); // Catch Ctrl+C for graceful shutdown

    printf("Welcome to the Exciting C Task Scheduler!\n");

    add_task("Task 1", 5, 2);   // Runs every 5 seconds, takes 2 seconds
    add_task("Task 2", 10, 4);  // Runs every 10 seconds, takes 4 seconds
    add_task("Task 3", 15, 6);  // Runs every 15 seconds, takes 6 seconds

    while (1) {
        check_tasks();
        cleanup_completed_tasks();
        display_tasks();
        sleep(1); // Check every second
    }

    return 0;
}