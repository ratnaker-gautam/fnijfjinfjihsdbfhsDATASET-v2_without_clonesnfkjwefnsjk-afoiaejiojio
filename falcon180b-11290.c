//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 100

typedef struct {
    int id;
    char name[20];
    int period;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Task;

void execute_task(Task* task) {
    printf("Executing task %d (%s) for %d time units...\n", task->id, task->name, task->burst_time);
    for (int i = 0; i < task->burst_time; i++) {
        printf(".");
        fflush(stdout);
        usleep(100000); // Sleep for 100ms
    }
    printf("\n");
}

void print_tasks(Task* tasks, int num_tasks) {
    printf("ID\tName\tPeriod\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < num_tasks; i++) {
        printf("%d\t%s\t%d\t%d\t%d\t%d\n", tasks[i].id, tasks[i].name, tasks[i].period, tasks[i].burst_time, tasks[i].waiting_time, tasks[i].turnaround_time);
    }
}

int main() {
    srand(time(NULL));

    Task tasks[MAX_TASKS];
    int num_tasks = 0;

    // Generate random tasks
    for (int i = 0; i < MAX_TASKS && num_tasks < MAX_TASKS; i++) {
        tasks[i].id = i + 1;
        tasks[i].name[0] = 'A' + rand() % 26;
        tasks[i].period = rand() % 50 + 1;
        tasks[i].burst_time = rand() % 50 + 1;
        tasks[i].waiting_time = 0;
        tasks[i].turnaround_time = 0;
        num_tasks++;
    }

    // Sort tasks by period
    for (int i = 1; i < num_tasks; i++) {
        for (int j = 0; j < num_tasks - i; j++) {
            if (tasks[j].period > tasks[j + 1].period) {
                Task temp = tasks[j];
                tasks[j] = tasks[j + 1];
                tasks[j + 1] = temp;
            }
        }
    }

    // Execute tasks
    for (int i = 0; i < num_tasks; i++) {
        printf("Executing task %d (%s)...\n", tasks[i].id, tasks[i].name);
        execute_task(&tasks[i]);
        printf("Task %d completed in %d time units.\n", tasks[i].id, tasks[i].burst_time);
    }

    // Print task information
    print_tasks(tasks, num_tasks);

    return 0;
}