//Code Llama-13B DATASET v1.0 Category: Task Scheduler ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

#define MAX_TASKS 10

typedef struct {
    char* name;
    int interval;
    int duration;
} task_t;

void task_scheduler(task_t tasks[], int num_tasks) {
    int i;
    int j;
    int status;
    pid_t pid;
    struct timespec start_time;
    struct timespec end_time;

    while (1) {
        // Check if any tasks are due to run
        for (i = 0; i < num_tasks; i++) {
            if (tasks[i].interval == 0) {
                // Task is due to run
                printf("Running task %s\n", tasks[i].name);

                // Run the task
                pid = fork();
                if (pid == 0) {
                    // Child process
                    execl(tasks[i].name, NULL);
                    exit(0);
                } else {
                    // Parent process
                    wait(&status);
                }

                // Update the interval for the task
                tasks[i].interval = tasks[i].duration;
            }
        }

        // Sleep for 1 second
        sleep(1);

        // Update the intervals for all tasks
        for (i = 0; i < num_tasks; i++) {
            tasks[i].interval--;
        }
    }
}

int main() {
    task_t tasks[] = {
        { "task1", 0, 5 },
        { "task2", 10, 10 },
        { "task3", 15, 15 },
        { "task4", 20, 20 },
        { "task5", 25, 25 },
        { "task6", 30, 30 },
        { "task7", 35, 35 },
        { "task8", 40, 40 },
        { "task9", 45, 45 },
        { "task10", 50, 50 }
    };

    task_scheduler(tasks, 10);

    return 0;
}