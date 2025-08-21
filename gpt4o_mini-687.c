//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10
#define NAME_LENGTH 50
#define SLEEP_TIME 1

typedef struct Task {
    char name[NAME_LENGTH];
    int id;
    int interval;
    int duration;
    int running;
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;

void *run_task(void *arg) {
    Task *task = (Task *)arg;
    printf("Task %s has entered the vortex of time.\n", task->name);
    
    time_t start = time(NULL);
    time_t end;

    while (task->running) {
        end = time(NULL);
        if (difftime(end, start) >= task->duration) {
            printf("Task %s has transformed into a whisper and vanishes.\n", task->name);
            task->running = 0;
        } else {
            printf("Task %s is dancing in the wind, waiting for the next call.\n", task->name);
            sleep(task->interval);
            printf("Task %s has embraced the echoes of ephemeral existence.\n", task->name);
        }
    }

    return NULL;
}

void schedule_task(char *name, int interval, int duration) {
    if (task_count >= MAX_TASKS) {
        printf("The garden of tasks is full, the door to creativity is closed.\n");
        return;
    }

    Task new_task;
    new_task.id = task_count;
    strncpy(new_task.name, name, NAME_LENGTH);
    new_task.interval = interval;
    new_task.duration = duration;
    new_task.running = 1;

    tasks[task_count] = new_task;
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, run_task, &tasks[task_count]);
    task_count++;
}

void kill_tasks() {
    printf("The hourglass of life has emptied; all tasks are to be silenced.\n");
    for (int i = 0; i < task_count; i++) {
        tasks[i].running = 0;
    }
}

void catch_signal(int signal) {
    printf("Received signal %d, gracefully letting the birds fly free.\n", signal);
    kill_tasks();
    exit(0);
}

int main() {
    signal(SIGINT, catch_signal);

    schedule_task("Dreams of Elysium", 3, 10);
    schedule_task("Whispers in the Shadows", 2, 7);
    schedule_task("Echoes of the Lost", 5, 15);

    while (1) {
        sleep(SLEEP_TIME);
        printf("The clock ticks, and the surreal plays continue...\n");
    }

    return 0;
}