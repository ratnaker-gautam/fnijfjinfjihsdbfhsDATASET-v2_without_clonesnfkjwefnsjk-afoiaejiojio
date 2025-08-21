//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_TASKS 5

typedef struct {
    void (*function)();
    char *name;
    int duration;
} task_t;

void print_tasks(task_t tasks[NUM_TASKS]) {
    printf("Task\tName\tDuration\n");
    for (int i = 0; i < NUM_TASKS; i++) {
        printf("%d\t%s\t%d\n", i + 1, tasks[i].name, tasks[i].duration);
    }
}

void execute_tasks(task_t tasks[NUM_TASKS]) {
    for (int i = 0; i < NUM_TASKS; i++) {
        tasks[i].function();
        printf("Task %s completed.\n", tasks[i].name);
        sleep(tasks[i].duration);
    }
}

void task1() {
    printf("Task 1 started.\n");
    sleep(2);
    printf("Task 1 completed.\n");
}

void task2() {
    printf("Task 2 started.\n");
    sleep(1);
    printf("Task 2 completed.\n");
}

void task3() {
    printf("Task 3 started.\n");
    sleep(3);
    printf("Task 3 completed.\n");
}

void task4() {
    printf("Task 4 started.\n");
    sleep(4);
    printf("Task 4 completed.\n");
}

void task5() {
    printf("Task 5 started.\n");
    sleep(5);
    printf("Task 5 completed.\n");
}

int main() {
    task_t tasks[NUM_TASKS] = {
        {task1, "Task 1", 2},
        {task2, "Task 2", 1},
        {task3, "Task 3", 3},
        {task4, "Task 4", 4},
        {task5, "Task 5", 5}
    };

    print_tasks(tasks);

    pthread_t threads[NUM_TASKS];

    for (int i = 0; i < NUM_TASKS; i++) {
        pthread_create(&threads[i], NULL, (void *)tasks[i].function, NULL);
        printf("Task %s started.\n", tasks[i].name);
    }

    for (int i = 0; i < NUM_TASKS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}