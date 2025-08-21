//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: medieval
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

#define MILLISEC 1000

// Structure to represent a task
typedef struct task {
    char *name;
    int arrival_time;
    int execution_time;
} task;

// Function to compare two tasks by their arrival times
int compare_tasks(const void *a, const void *b) {
    const task *ta = (const task *)a;
    const task *tb = (const task *)b;

    return ta->arrival_time - tb->arrival_time;
}

// Function to schedule tasks using the Round Robin algorithm
void round_robin(task *tasks, int num_tasks, int quantum) {
    int current_time = 0;
    int i = 0;

    while (i < num_tasks) {
        // If the current task has not finished executing
        if (tasks[i].execution_time > 0) {
            // Execute the task for the specified quantum
            if (tasks[i].execution_time >= quantum) {
                tasks[i].execution_time -= quantum;
                current_time += quantum;
            } else {
                current_time += tasks[i].execution_time;
                tasks[i].execution_time = 0;
            }
            
            printf("%s executed for %d milliseconds at %d milliseconds\n", tasks[i].name, quantum, current_time);
        } else {
            i++;
        }
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    task tasks[] = {
        {"Task1", 500, 1000},
        {"Task2", 1000, 500},
        {"Task3", 1500, 750},
        {"Task4", 2000, 250},
        {"Task5", 2500, 1000},
        {"Task6", 3000, 500},
        {"Task7", 3500, 750},
        {"Task8", 4000, 250},
        {"Task9", 4500, 1000},
        {"Task10", 5000, 500},
    };

    int num_tasks = sizeof(tasks) / sizeof(tasks[0]);
    int quantum = 500; // Specify the quantum for round-robin scheduling

    // Sort the tasks by their arrival times
    qsort(tasks, num_tasks, sizeof(task), compare_tasks);

    // Schedule the tasks using the Round Robin algorithm
    round_robin(tasks, num_tasks, quantum);

    return 0;
}