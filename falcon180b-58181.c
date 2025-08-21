//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10

typedef struct {
    char name[20];
    int priority;
    void (*task)(void *param);
    void *param;
    int period;
    struct tm start_time;
    struct tm end_time;
} Task;

Task tasks[MAX_TASKS];
int num_tasks = 0;

void *runner(void *param) {
    while (1) {
        time_t now = time(NULL);
        struct tm *tm = localtime(&now);

        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].start_time.tm_hour == tm->tm_hour &&
                tasks[i].start_time.tm_min == tm->tm_min &&
                tasks[i].start_time.tm_sec == tm->tm_sec) {
                tasks[i].task(tasks[i].param);
            }
        }

        sleep(1);
    }

    return NULL;
}

int add_task(char *name, int priority, void (*task)(void *param), void *param, int period, int start_hour, int start_min, int start_sec) {
    if (num_tasks >= MAX_TASKS) {
        return -1;
    }

    struct tm start_time, end_time;
    start_time.tm_hour = start_hour;
    start_time.tm_min = start_min;
    start_time.tm_sec = start_sec;

    end_time.tm_hour = start_hour;
    end_time.tm_min = start_min;
    end_time.tm_sec = start_sec + period;

    tasks[num_tasks].name[0] = '\0';
    strncpy(tasks[num_tasks].name, name, 19);
    tasks[num_tasks].priority = priority;
    tasks[num_tasks].task = task;
    tasks[num_tasks].param = param;
    tasks[num_tasks].period = period;
    tasks[num_tasks].start_time = start_time;
    tasks[num_tasks].end_time = end_time;

    num_tasks++;

    return 0;
}

int main() {
    add_task("Task 1", 1, (void *)runner, NULL, 10, 0, 0, 0);
    add_task("Task 2", 2, (void *)runner, NULL, 20, 0, 0, 0);

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, runner, NULL);

    while (1) {
        sleep(1);
    }

    return 0;
}