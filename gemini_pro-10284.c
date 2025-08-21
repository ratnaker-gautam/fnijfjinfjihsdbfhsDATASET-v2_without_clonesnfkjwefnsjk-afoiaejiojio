//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>

typedef struct Task {
    int id;
    char *cmd;
    int interval;
    struct timeval last_run;
} Task;

// Global array of tasks
Task tasks[] = {
    {1, "echo 'Task 1 running'", 1000000},
    {2, "echo 'Task 2 running'", 2000000},
    {3, "echo 'Task 3 running'", 3000000},
};

// Number of tasks
int num_tasks = sizeof(tasks) / sizeof(Task);

// Signal handler to handle SIGALRM signal
void alarm_handler(int signum) {
    // Loop through all tasks
    for (int i = 0; i < num_tasks; i++) {
        // Check if task is due to run
        struct timeval now;
        gettimeofday(&now, NULL);
        if (now.tv_sec - tasks[i].last_run.tv_sec >= tasks[i].interval / 1000000 && now.tv_usec - tasks[i].last_run.tv_usec >= (tasks[i].interval % 1000000)) {
            // Run task
            system(tasks[i].cmd);

            // Update last run time
            tasks[i].last_run = now;
        }
    }

    // Set alarm for next tick
    alarm(1);
}

int main() {
    // Set up signal handler
    signal(SIGALRM, alarm_handler);

    // Set initial alarm
    alarm(1);

    // Main loop
    while (1) {
        // Sleep until next alarm
        pause();
    }

    return 0;
}