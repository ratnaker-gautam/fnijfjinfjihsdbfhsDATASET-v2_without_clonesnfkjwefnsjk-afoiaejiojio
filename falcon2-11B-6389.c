//Falcon2-11B DATASET v1.0 Category: Task Scheduler ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_TASKS 10

typedef struct task {
    int id;
    int priority;
    int execution_time;
    char command[100];
} Task;

int main() {
    srand(time(0));

    Task tasks[MAX_TASKS];
    int num_tasks = 5;

    for (int i = 0; i < num_tasks; i++) {
        tasks[i].id = rand() % MAX_TASKS;
        tasks[i].priority = rand() % 100;
        tasks[i].execution_time = rand() % 100;
        tasks[i].command[0] = rand() % 26 + 'a';
        tasks[i].command[1] = rand() % 26 + 'a';
        tasks[i].command[2] = rand() % 26 + 'a';
        tasks[i].command[3] = rand() % 26 + 'a';
        tasks[i].command[4] = rand() % 26 + 'a';
        tasks[i].command[5] = rand() % 26 + 'a';
        tasks[i].command[6] = rand() % 26 + 'a';
        tasks[i].command[7] = rand() % 26 + 'a';
        tasks[i].command[8] = rand() % 26 + 'a';
        tasks[i].command[9] = rand() % 26 + 'a';
    }

    srand(time(0));
    int selected_task = rand() % num_tasks;

    while (1) {
        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].id == selected_task) {
                printf("Executing task: %s\n", tasks[i].command);
                break;
            }
        }

        sleep(tasks[selected_task].execution_time);

        srand(time(0));
        selected_task = rand() % num_tasks;
    }

    return 0;
}