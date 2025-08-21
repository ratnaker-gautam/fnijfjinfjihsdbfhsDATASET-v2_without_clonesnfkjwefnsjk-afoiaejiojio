//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_DELAY 1000

// Struct to represent a task
typedef struct {
    char name[20];
    int delay;
    int priority;
    int id;
} Task;

// Function to compare two tasks based on their delay
int compare(const void *a, const void *b) {
    Task *t1 = (Task *)a;
    Task *t2 = (Task *)b;

    if (t1->delay < t2->delay)
        return -1;
    else if (t1->delay == t2->delay)
        return 0;
    else
        return 1;
}

// Function to schedule tasks
void schedule(Task *tasks, int n) {
    qsort(tasks, n, sizeof(Task), compare);

    for (int i = 0; i < n; i++) {
        printf("Task %s scheduled at time %d\n", tasks[i].name, tasks[i].id * tasks[i].delay);
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create tasks
    Task tasks[MAX_TASKS];

    for (int i = 0; i < MAX_TASKS; i++) {
        strcpy(tasks[i].name, "Task");
        tasks[i].delay = rand() % MAX_DELAY + 1;
        tasks[i].priority = rand() % 10;
        tasks[i].id = i + 1;
    }

    // Schedule tasks
    schedule(tasks, MAX_TASKS);

    return 0;
}