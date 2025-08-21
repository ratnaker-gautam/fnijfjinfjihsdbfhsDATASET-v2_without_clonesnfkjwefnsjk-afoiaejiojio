//Code Llama-13B DATASET v1.0 Category: Task Scheduler ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_TASK_NAME_LEN 50

typedef struct {
    char name[MAX_TASK_NAME_LEN];
    time_t time;
    void (*func)();
} Task;

void print_task(Task task) {
    printf("%s at %s", task.name, ctime(&task.time));
}

int main() {
    Task tasks[MAX_TASKS];
    int num_tasks = 0;

    // Add tasks to the array
    tasks[num_tasks++] = (Task) {
        .name = "Task 1",
        .time = time(NULL) + 30,
        .func = print_task
    };
    tasks[num_tasks++] = (Task) {
        .name = "Task 2",
        .time = time(NULL) + 60,
        .func = print_task
    };

    // Loop until all tasks have been executed
    while (num_tasks > 0) {
        // Find the next task to execute
        int next_task_index = 0;
        for (int i = 1; i < num_tasks; i++) {
            if (tasks[i].time < tasks[next_task_index].time) {
                next_task_index = i;
            }
        }

        // Execute the next task
        Task next_task = tasks[next_task_index];
        next_task.func();

        // Remove the task from the array
        tasks[next_task_index] = tasks[num_tasks - 1];
        num_tasks--;
    }

    return 0;
}