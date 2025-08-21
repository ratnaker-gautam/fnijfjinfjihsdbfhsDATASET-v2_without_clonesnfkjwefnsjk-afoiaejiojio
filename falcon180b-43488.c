//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_PRIORITY 10

// Task structure
typedef struct task {
    char name[20];
    int priority;
    int period;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Task;

// Function prototypes
void init_tasks(Task* tasks);
int compare_tasks(const void* a, const void* b);
void print_tasks(Task* tasks);
void execute_task(Task* tasks, int current_time);
void update_task_stats(Task* tasks, int current_time);

int main() {
    Task tasks[MAX_TASKS];
    init_tasks(tasks);

    int current_time = 0;
    while (current_time < 100) {
        execute_task(tasks, current_time);
        current_time++;
    }

    print_tasks(tasks);

    return 0;
}

// Initialize tasks with random names, priorities, periods, and burst times
void init_tasks(Task* tasks) {
    srand(time(NULL));
    for (int i = 0; i < MAX_TASKS; i++) {
        sprintf(tasks[i].name, "Task %d", i);
        tasks[i].priority = rand() % MAX_PRIORITY;
        tasks[i].period = rand() % 10;
        tasks[i].burst_time = rand() % 20;
    }
}

// Compare tasks by priority
int compare_tasks(const void* a, const void* b) {
    const Task* task_a = (const Task*)a;
    const Task* task_b = (const Task*)b;
    return task_a->priority - task_b->priority;
}

// Print tasks in order of priority
void print_tasks(Task* tasks) {
    qsort(tasks, MAX_TASKS, sizeof(Task), compare_tasks);
    for (int i = 0; i < MAX_TASKS; i++) {
        printf("%s\n", tasks[i].name);
    }
}

// Execute the next task in the list
void execute_task(Task* tasks, int current_time) {
    Task* current_task = &tasks[0];
    for (int i = 1; i < MAX_TASKS; i++) {
        if (tasks[i].priority > current_task->priority) {
            current_task = &tasks[i];
        }
    }

    if (current_time >= current_task->period) {
        current_task->burst_time--;
        if (current_task->burst_time == 0) {
            current_task->burst_time = current_task->period;
        }
        current_task->waiting_time += current_time - (current_task->period - current_task->burst_time);
        current_task->turnaround_time += current_time - (current_task->period - current_task->burst_time);
    } else {
        current_task->waiting_time += current_time - (current_task->period - current_task->burst_time);
    }
}

// Update task statistics
void update_task_stats(Task* tasks, int current_time) {
    for (int i = 0; i < MAX_TASKS; i++) {
        if (tasks[i].burst_time > 0) {
            tasks[i].burst_time--;
            if (tasks[i].burst_time == 0) {
                tasks[i].burst_time = tasks[i].period;
            }
        }
    }
}