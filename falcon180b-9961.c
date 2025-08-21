//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_PRIORITY 10
#define MAX_NAME_LEN 50
#define MAX_EXEC_TIME 100

typedef struct {
    char name[MAX_NAME_LEN];
    int priority;
    int exec_time;
    int completed;
} Task;

Task tasks[MAX_TASKS];
int num_tasks;

void add_task(char* name, int priority, int exec_time) {
    if (num_tasks >= MAX_TASKS) {
        printf("Error: Task list is full.\n");
        return;
    }

    strncpy(tasks[num_tasks].name, name, MAX_NAME_LEN);
    tasks[num_tasks].priority = priority;
    tasks[num_tasks].exec_time = exec_time;
    tasks[num_tasks].completed = 0;

    num_tasks++;
}

void print_task_list() {
    printf("Task List:\n");
    for (int i = 0; i < num_tasks; i++) {
        printf("%d. %s (%d)\n", i+1, tasks[i].name, tasks[i].priority);
    }
}

void run_tasks() {
    printf("Starting tasks...\n");

    for (int i = 0; i < num_tasks; i++) {
        if (!tasks[i].completed) {
            int time_to_complete = tasks[i].exec_time / tasks[i].priority;

            printf("%s is running...\n", tasks[i].name);

            for (int j = 0; j < time_to_complete; j++) {
                printf(".");
                fflush(stdout);
                usleep(100000);
            }

            printf("\n%s completed.\n", tasks[i].name);
            tasks[i].completed = 1;
        }
    }
}

int main() {
    printf("Cyberpunk Task Scheduler\n");

    add_task("Hack Mainframe", 10, 50);
    add_task("Steal Data", 5, 30);
    add_task("Crack Encryption", 7, 40);

    print_task_list();

    run_tasks();

    return 0;
}