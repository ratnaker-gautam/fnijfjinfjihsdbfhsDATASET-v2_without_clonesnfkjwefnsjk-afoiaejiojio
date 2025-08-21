//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10

typedef struct {
    int id;
    char name[50];
    int interval; // seconds
    int repeat; // number of times to repeat
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int task_count;
    int stop;
} Scheduler;

Scheduler scheduler;

void* execute_task(void* arg) {
    Task* task = (Task*)arg;
    for (int i = 0; i < task->repeat; i++) {
        printf("Executing Task %d: %s\n", task->id, task->name);
        sleep(task->interval);
    }
    return NULL;
}

void add_task(const char* name, int interval, int repeat) {
    if (scheduler.task_count >= MAX_TASKS) {
        printf("Task limit reached!\n");
        return;
    }
    Task new_task;
    new_task.id = scheduler.task_count + 1; // Start IDs from 1
    strncpy(new_task.name, name, sizeof(new_task.name) - 1);
    new_task.interval = interval;
    new_task.repeat = repeat;
    scheduler.tasks[scheduler.task_count++] = new_task;

    printf("Task %d added: %s every %d seconds, repeat %d times.\n",
           new_task.id, new_task.name, new_task.interval, new_task.repeat);
}

void* scheduler_run(void* arg) {
    while (!scheduler.stop) {
        for (int i = 0; i < scheduler.task_count; i++) {
            if (scheduler.tasks[i].repeat > 0) {
                pthread_t thread;
                pthread_create(&thread, NULL, execute_task, (void*)&scheduler.tasks[i]);
                pthread_detach(thread);
                // Decrease repeat count
                scheduler.tasks[i].repeat--;
                sleep(scheduler.tasks[i].interval); // Wait for the next interval
            }
        }
        sleep(1); // Sleep to avoid busy waiting
    }
    return NULL;
}

void display_tasks() {
    printf("Currently scheduled tasks:\n");
    for (int i = 0; i < scheduler.task_count; i++) {
        printf("Task %d: %s, Interval: %d seconds, Remaining repeat: %d\n",
               scheduler.tasks[i].id, scheduler.tasks[i].name,
               scheduler.tasks[i].interval, scheduler.tasks[i].repeat);
    }
}

void stop_scheduler() {
    scheduler.stop = 1;
}

int main() {
    scheduler.task_count = 0;
    scheduler.stop = 0;

    // Start the scheduled task execution
    pthread_t scheduler_thread;
    pthread_create(&scheduler_thread, NULL, scheduler_run, NULL);

    // Adding some example tasks
    add_task("Task A", 2, 5);
    add_task("Task B", 3, 3);
    add_task("Task C", 1, 10);

    char command[50];

    // User command interface
    printf("Type 'exit' to stop the scheduler.\n");
    while (1) {
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            stop_scheduler();
            break;
        } else if (strcmp(command, "display") == 0) {
            display_tasks();
        } else {
            printf("Unknown command. Type 'display' to see tasks or 'exit' to quit.\n");
        }
    }

    // Wait for the scheduler to complete
    pthread_join(scheduler_thread, NULL);
    printf("Scheduler stopped. Exiting program.\n");
    return 0;
}