//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_TASKS 10

typedef struct {
    char *name;
    int time; // Time in seconds
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} TaskScheduler;

void initScheduler(TaskScheduler *scheduler) {
    scheduler->count = 0;
}

void addTask(TaskScheduler *scheduler, char *name, int time) {
    if (scheduler->count < MAX_TASKS) {
        scheduler->tasks[scheduler->count].name = name;
        scheduler->tasks[scheduler->count].time = time;
        scheduler->count++;
    } else {
        printf("Alas! The schedule is full! Cannot add more tasks.\n");
    }
}

void runScheduler(TaskScheduler *scheduler) {
    printf("The fated tasks of our star-crossed lovers:\n");
    for (int i = 0; i < scheduler->count; i++) {
        printf("Task: %s, will commence in %d seconds...\n", 
                scheduler->tasks[i].name, scheduler->tasks[i].time);
        sleep(scheduler->tasks[i].time); // Simulate task delay
        printf("As fate would have it, the task '%s' hath begun!\n", 
                scheduler->tasks[i].name);
    }
    printf("All tasks are completed, yet their tragic love remains immortal.\n");
}

void displayTasks(TaskScheduler *scheduler) {
    printf("Scheduled Tasks:\n");
    for (int i = 0; i < scheduler->count; i++) {
        printf("%d. %s (in %d seconds)\n", 
                i + 1, scheduler->tasks[i].name, scheduler->tasks[i].time);
    }
}

int main() {
    TaskScheduler scheduler;
    initScheduler(&scheduler);

    addTask(&scheduler, "Romeo's first glance upon Juliet", 2);
    addTask(&scheduler, "Juliet standing on her balcony", 3);
    addTask(&scheduler, "The secret meeting in the garden", 4);
    addTask(&scheduler, "The whisper of a forbidden love", 2);
    addTask(&scheduler, "The tragic farewell", 5);
    addTask(&scheduler, "The duel between Tybalt and Mercutio", 3);
    addTask(&scheduler, "The poison that seals their fate", 2);
    addTask(&scheduler, "The somber tomb of the Capulets", 4);
    addTask(&scheduler, "A love that transcends life and death", 3);
    addTask(&scheduler, "A final farewell, tragic yet beautiful", 2);

    displayTasks(&scheduler);

    printf("Let the scenes unfold!\n");
    runScheduler(&scheduler);

    return 0;
}