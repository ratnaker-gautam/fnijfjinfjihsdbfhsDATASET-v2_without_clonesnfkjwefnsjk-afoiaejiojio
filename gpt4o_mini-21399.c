//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_TASKS 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int priority; // Lower number means higher priority
    void (*task_func)(void);
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} TaskScheduler;

void fibonacci_series() {
    int n, t1 = 0, t2 = 1, nextTerm;
    printf("Enter the number of terms: ");
    scanf("%d", &n);
    printf("Fibonacci Series: ");
    for (int i = 1; i <= n; ++i) {
        printf("%d, ", t1);
        nextTerm = t1 + t2;
        t1 = t2;
        t2 = nextTerm;
    }
    printf("...\n");
}

void random_number_generator() {
    int randomNum = rand() % 100;
    printf("Random Number: %d\n", randomNum);
}

void string_reversal() {
    char str[100];
    printf("Enter a string to reverse: ");
    scanf("%s", str);
    int lastIndex = strlen(str) - 1;
    printf("Reversed String: ");
    for (int i = lastIndex; i >= 0; i--) {
        putchar(str[i]);
    }
    printf("\n");
}

int compare_tasks(const void *a, const void *b) {
    Task *taskA = (Task *)a;
    Task *taskB = (Task *)b;
    return taskA->priority - taskB->priority;
}

void execute_task(Task task) {
    printf("Executing task: %s\n", task.name);
    task.task_func();
}

void init_scheduler(TaskScheduler *scheduler) {
    scheduler->count = 0;
}

int add_task(TaskScheduler *scheduler, char *name, int priority, void (*task_func)(void)) {
    if (scheduler->count < MAX_TASKS) {
        strcpy(scheduler->tasks[scheduler->count].name, name);
        scheduler->tasks[scheduler->count].priority = priority;
        scheduler->tasks[scheduler->count].task_func = task_func;
        scheduler->count++;
        return 1;
    } else {
        printf("Scheduler is full!\n");
        return 0;
    }
}

void schedule_tasks(TaskScheduler *scheduler) {
    qsort(scheduler->tasks, scheduler->count, sizeof(Task), compare_tasks);
    for (int i = 0; i < scheduler->count; i++) {
        execute_task(scheduler->tasks[i]);
    }
}

int main() {
    srand(time(0)); // Seed the random number generator
    TaskScheduler scheduler;
    init_scheduler(&scheduler);

    add_task(&scheduler, "Fibonacci Series", 1, fibonacci_series);
    add_task(&scheduler, "Random Number Generation", 3, random_number_generator);
    add_task(&scheduler, "String Reversal", 2, string_reversal);
    
    printf("Tasks scheduled...\n");
    schedule_tasks(&scheduler);

    return 0;
}