//Falcon2-11B DATASET v1.0 Category: Task Scheduler ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct task {
    int id;
    int start_time;
    int end_time;
    int priority;
};

struct task tasks[100];
int num_tasks = 0;

int main(int argc, char *argv[]) {
    srand(time(NULL));
    int num_tasks_to_generate = 10;
    for (int i = 0; i < num_tasks_to_generate; i++) {
        tasks[i].id = i + 1;
        tasks[i].start_time = rand() % 1000;
        tasks[i].end_time = tasks[i].start_time + rand() % 1000;
        tasks[i].priority = rand() % 10 + 1;
        printf("Task %d: %d-%d, priority %d\n", i + 1, tasks[i].start_time, tasks[i].end_time, tasks[i].priority);
        num_tasks++;
    }
    int num_tasks_to_process = num_tasks;
    while (num_tasks > 0) {
        struct task *current_task = NULL;
        struct task *next_task = NULL;
        struct task *last_task = NULL;
        int earliest_start_time = 1000;
        int earliest_end_time = 0;
        int highest_priority = 0;
        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].end_time < earliest_start_time) {
                earliest_start_time = tasks[i].end_time;
                earliest_end_time = tasks[i].end_time;
                current_task = &tasks[i];
                next_task = &tasks[i + 1];
                last_task = &tasks[i + 1];
            } else if (tasks[i].end_time == earliest_start_time && tasks[i].priority > highest_priority) {
                highest_priority = tasks[i].priority;
                current_task = &tasks[i];
                next_task = &tasks[i + 1];
                last_task = &tasks[i + 1];
            } else if (tasks[i].end_time == earliest_start_time && tasks[i].priority == highest_priority && tasks[i].id < next_task->id) {
                current_task = &tasks[i];
                next_task = &tasks[i + 1];
                last_task = &tasks[i + 1];
            }
        }
        printf("Processing task %d: %d-%d, priority %d\n", current_task->id, current_task->start_time, current_task->end_time, current_task->priority);
        num_tasks--;
        if (current_task->end_time < earliest_start_time) {
            earliest_start_time = current_task->end_time;
            earliest_end_time = current_task->end_time;
            current_task = &tasks[0];
            next_task = &tasks[1];
            last_task = &tasks[1];
        } else if (current_task->end_time == earliest_start_time && current_task->priority > highest_priority) {
            highest_priority = current_task->priority;
            current_task = &tasks[0];
            next_task = &tasks[1];
            last_task = &tasks[1];
        } else if (current_task->end_time == earliest_start_time && current_task->priority == highest_priority && current_task->id < next_task->id) {
            current_task = &tasks[0];
            next_task = &tasks[1];
            last_task = &tasks[1];
        }
        while (current_task->end_time < earliest_end_time) {
            current_task->end_time += rand() % 1000;
            num_tasks++;
        }
        if (current_task->end_time == earliest_end_time) {
            current_task->end_time += rand() % 1000;
            num_tasks++;
        }
        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].end_time == current_task->end_time) {
                tasks[i].end_time += rand() % 1000;
                num_tasks++;
            }
        }
    }
    printf("Done!\n");
    return 0;
}