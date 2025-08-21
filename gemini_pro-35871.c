//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 10
#define MAX_TIME_SLOTS 100

typedef struct task {
    int id;
    int arrival_time;
    int execution_time;
} task_t;

typedef struct time_slot {
    int task_id;
    int start_time;
    int end_time;
} time_slot_t;

void generate_tasks(task_t *tasks, int num_tasks) {
    int i;
    for (i = 0; i < num_tasks; i++) {
        tasks[i].id = i + 1;
        tasks[i].arrival_time = rand() % MAX_TIME_SLOTS;
        tasks[i].execution_time = rand() % MAX_TIME_SLOTS;
    }
}

void print_tasks(task_t *tasks, int num_tasks) {
    int i;
    for (i = 0; i < num_tasks; i++) {
        printf("Task %d: arrival_time = %d, execution_time = %d\n",
               tasks[i].id, tasks[i].arrival_time, tasks[i].execution_time);
    }
}

void schedule_tasks(task_t *tasks, int num_tasks, time_slot_t *time_slots, int num_time_slots) {
    int i, j;
    int current_time = 0;
    for (i = 0; i < num_tasks; i++) {
        for (j = 0; j < num_time_slots; j++) {
            if (time_slots[j].task_id == 0 && current_time >= tasks[i].arrival_time && current_time + tasks[i].execution_time <= num_time_slots) {
                time_slots[j].task_id = tasks[i].id;
                time_slots[j].start_time = current_time;
                time_slots[j].end_time = current_time + tasks[i].execution_time;
                current_time += tasks[i].execution_time;
                break;
            }
        }
    }
}

void print_time_slots(time_slot_t *time_slots, int num_time_slots) {
    int i;
    for (i = 0; i < num_time_slots; i++) {
        printf("Time slot %d: task_id = %d, start_time = %d, end_time = %d\n",
               i, time_slots[i].task_id, time_slots[i].start_time, time_slots[i].end_time);
    }
}

int main() {
    int num_tasks = 5;
    int num_time_slots = 100;

    task_t tasks[MAX_TASKS];
    time_slot_t time_slots[MAX_TIME_SLOTS];

    generate_tasks(tasks, num_tasks);
    print_tasks(tasks, num_tasks);
    schedule_tasks(tasks, num_tasks, time_slots, num_time_slots);
    print_time_slots(time_slots, num_time_slots);

    return 0;
}