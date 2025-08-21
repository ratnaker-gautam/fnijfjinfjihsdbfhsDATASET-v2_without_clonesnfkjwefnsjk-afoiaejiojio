//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>

typedef enum _TaskState {
    TASK_IDLE,
    TASK_RUNNING,
    TASK_PAUSED,
    TASK_DONE
} TaskState;

typedef struct _Task {
    void (*func)(void *arg);
    void *arg;
    time_t start_time;
    time_t end_time;
    TaskState state;
} Task;

Task task_list[10];
int num_tasks = 0;

void add_task(void (*func)(void *arg), void *arg) {
    if (num_tasks == 10) {
        printf("Task list is full\n");
        return;
    }

    task_list[num_tasks].func = func;
    task_list[num_tasks].arg = arg;
    task_list[num_tasks].start_time = time(NULL);
    task_list[num_tasks].end_time = 0;
    task_list[num_tasks].state = TASK_IDLE;

    num_tasks++;
}

void run_tasks() {
    while (1) {
        for (int i = 0; i < num_tasks; i++) {
            Task *task = &task_list[i];

            switch (task->state) {
                case TASK_IDLE:
                    if (time(NULL) >= task->start_time) {
                        task->state = TASK_RUNNING;
                        task->func(task->arg);
                        task->end_time = time(NULL);
                    }
                    break;

                case TASK_RUNNING:
                    if (time(NULL) >= task->end_time) {
                        task->state = TASK_DONE;
                    }
                    break;

                case TASK_PAUSED:
                    // Do nothing
                    break;

                case TASK_DONE:
                    // Remove the task from the list
                    for (int j = i; j < num_tasks - 1; j++) {
                        task_list[j] = task_list[j + 1];
                    }
                    num_tasks--;
                    break;
            }
        }

        sleep(1);
    }
}

void task1(void *arg) {
    printf("Task 1 running\n");
    sleep(5);
}

void task2(void *arg) {
    printf("Task 2 running\n");
    sleep(10);
}

int main() {
    add_task(task1, NULL);
    add_task(task2, NULL);

    run_tasks();

    return 0;
}