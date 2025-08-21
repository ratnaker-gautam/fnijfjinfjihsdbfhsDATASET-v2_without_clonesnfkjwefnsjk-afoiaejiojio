//LLAMA2-13B DATASET v1.0 Category: Task Scheduler ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 5
#define DELAY_MIN 1000
#define DELAY_MAX 3600000

// Global variables
int numTasks = 0;
struct task {
    int id;
    int delay;
    void (*function)();
};
struct task tasks[MAX_TASKS];

// Function to schedule a task
void scheduleTask(int id, int delay, void (*function)()) {
    tasks[numTasks].id = id;
    tasks[numTasks].delay = delay;
    tasks[numTasks].function = function;
    numTasks++;
}

// Function to execute the next task
void executeNextTask() {
    if (numTasks > 0) {
        int currentTaskId = tasks[0].id;
        void (*currentTaskFunction)() = tasks[0].function;

        // Calculate the delay between current task and the next task
        int delay = tasks[0].delay + (rand() % DELAY_MAX - DELAY_MIN) + DELAY_MIN;

        // Print the current task and the next task
        printf("Current task: %d\nNext task: %d (in %d seconds)\n", currentTaskId, tasks[1].id, delay);

        // Call the current task function
        currentTaskFunction();

        // Sleep for the delay between current task and the next task
        sleep(delay);

        // Decrease the number of tasks
        numTasks--;

        // Check if there are no more tasks
        if (numTasks == 0) {
            printf("All tasks have been executed\n");
            return;
        }

        // Schedule the next task
        scheduleTask(tasks[1].id, tasks[1].delay, tasks[1].function);
    }
}

int main() {
    // Schedule some tasks
    scheduleTask(1, 1000, printf("Task 1\n"));
    scheduleTask(2, 2000, printf("Task 2\n"));
    scheduleTask(3, 3000, printf("Task 3\n"));

    // Execute the next task
    executeNextTask();

    return 0;
}