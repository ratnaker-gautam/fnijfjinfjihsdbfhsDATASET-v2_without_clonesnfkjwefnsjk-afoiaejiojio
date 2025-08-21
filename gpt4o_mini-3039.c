//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50

typedef struct {
    char name[TASK_NAME_LEN];
    int interval; // in seconds
    int remaining_time; // countdown
    void (*task_function)(); // pointer to task function
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} TaskScheduler;

TaskScheduler scheduler;

void sampleTask1() {
    printf("Task 1 executed: %s\n", ctime(&(time_t){time(NULL)}));
}

void sampleTask2() {
    printf("Task 2 executed: %s\n", ctime(&(time_t){time(NULL)}));
}

void addTask(const char *name, int interval, void (*task_function)()) {
    if (scheduler.count >= MAX_TASKS) {
        fprintf(stderr, "Error: Maximum tasks limit reached.\n");
        return;
    }
    strncpy(scheduler.tasks[scheduler.count].name, name, TASK_NAME_LEN);
    scheduler.tasks[scheduler.count].interval = interval;
    scheduler.tasks[scheduler.count].remaining_time = interval;
    scheduler.tasks[scheduler.count].task_function = task_function;
    scheduler.count++;
}

void scheduleTasks() {
    while (1) {
        time_t current_time = time(NULL);
        for (int i = 0; i < scheduler.count; i++) {
            if (scheduler.tasks[i].remaining_time <= 0) {
                // Execute the task function
                scheduler.tasks[i].task_function();
                // Reset the timer
                scheduler.tasks[i].remaining_time = scheduler.tasks[i].interval;
            } else {
                // Countdown the remaining time
                scheduler.tasks[i].remaining_time--;
            }
        }
        sleep(1); // Sleep for 1 second before the next iteration
    }
}

void handleSignal(int signal) {
    if (signal == SIGINT) {
        printf("\nScheduler is stopping...\n");
        exit(0);
    }
}

int main() {
    signal(SIGINT, handleSignal); // Handle Ctrl+C signal

    // Initialize the task scheduler
    scheduler.count = 0;

    // Add sample tasks
    addTask("Sample Task 1", 5, sampleTask1);
    addTask("Sample Task 2", 10, sampleTask2);

    printf("Task Scheduler Started...\n");

    // Start scheduling tasks
    scheduleTasks();

    return 0;
}