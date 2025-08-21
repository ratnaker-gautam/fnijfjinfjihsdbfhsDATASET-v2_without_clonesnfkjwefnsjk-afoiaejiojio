//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50

typedef struct {
    char name[TASK_NAME_LEN];
    time_t scheduled_time;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} TaskScheduler;

void init_scheduler(TaskScheduler* scheduler) {
    scheduler->count = 0;
}

int add_task(TaskScheduler* scheduler, const char* name, time_t scheduled_time) {
    if (scheduler->count >= MAX_TASKS) {
        printf("Task limit reached!\n");
        return -1;
    }
    strncpy(scheduler->tasks[scheduler->count].name, name, TASK_NAME_LEN);
    scheduler->tasks[scheduler->count].scheduled_time = scheduled_time;
    scheduler->count++;
    return 0;
}

void run_tasks(TaskScheduler* scheduler) {
    time_t current_time;
    while (1) {
        current_time = time(NULL);
        for (int i = 0; i < scheduler->count; i++) {
            if (scheduler->tasks[i].scheduled_time <= current_time) {
                printf("Executing task: %s\n", scheduler->tasks[i].name);
                // Remove task after execution
                for (int j = i; j < scheduler->count - 1; j++) {
                    scheduler->tasks[j] = scheduler->tasks[j + 1];
                }
                scheduler->count--;
                i--; // Adjust index after removal
            }
        }
        sleep(1); // Sleep for a second before checking again
    }
}

int main() {
    TaskScheduler scheduler;
    init_scheduler(&scheduler);

    char task_name[TASK_NAME_LEN];
    time_t schedule_time;
    struct tm schedule_tm;

    printf("Task Scheduler - Add tasks to schedule\n");
    while (1) {
        printf("Enter task name (or 'exit' to quit): ");
        fgets(task_name, TASK_NAME_LEN, stdin);
        task_name[strcspn(task_name, "\n")] = 0; // Remove newline character

        if (strcmp(task_name, "exit") == 0) {
            break;
        }

        printf("Enter scheduled time (YYYY-MM-DD HH:MM): ");
        char time_input[20];
        fgets(time_input, sizeof(time_input), stdin);
        strptime(time_input, "%Y-%m-%d %H:%M", &schedule_tm);

        // Convert struct tm to time_t
        schedule_time = mktime(&schedule_tm);
        if (schedule_time == (time_t)(-1)) {
            printf("Invalid time entered. Please try again.\n");
            continue;
        }

        if (add_task(&scheduler, task_name, schedule_time) == 0) {
            printf("Task '%s' scheduled for %s", task_name, asctime(&schedule_tm));
        }
    }

    printf("Starting task scheduler...\n");
    run_tasks(&scheduler);

    return 0;
}