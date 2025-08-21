//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

#define MAX_TASKS 100
#define NAME_LENGTH 50
#define BUFFER_LENGTH 256

typedef struct {
    char name[NAME_LENGTH];
    time_t schedule_time;
    int interval; // interval in seconds
    int repeat; // number of times to repeat, -1 for infinite
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;

void add_task(const char *name, time_t time, int interval, int repeat) {
    if (task_count >= MAX_TASKS) {
        printf("Maximum task limit reached! Cannot add more tasks.\n");
        return;
    }

    strncpy(tasks[task_count].name, name, NAME_LENGTH);
    tasks[task_count].schedule_time = time;
    tasks[task_count].interval = interval;
    tasks[task_count].repeat = repeat;
    task_count++;

    printf("Task '%s' added for execution at %s\n", name, ctime(&time));
}

void list_tasks() {
    printf("\nScheduled Tasks:\n");
    for (int i = 0; i < task_count; i++) {
        printf("Task %d: '%s' scheduled for %s", i + 1, tasks[i].name, ctime(&tasks[i].schedule_time));
    }
    printf("\n");
}

int task_due(Task* task) {
    time_t current_time = time(NULL);
    return (difftime(current_time, task->schedule_time) >= 0);
}

void execute_task(Task* task) {
    printf("Executing task: %s\n", task->name);
    sleep(2); // Simulating task execution
}

void task_scheduler() {
    while (1) {
        for (int i = 0; i < task_count; i++) {
            if (task_due(&tasks[i])) {
                execute_task(&tasks[i]);

                if (tasks[i].repeat > 0) {
                    tasks[i].repeat--;
                }

                if (tasks[i].repeat == 0) {
                    // Task is completed, remove it
                    printf("Task '%s' has completed its repetitions and will be removed.\n", tasks[i].name);
                    tasks[i] = tasks[--task_count]; // Remove task
                    i--; // Adjust index for the next iteration
                } else {
                    // Reschedule the task
                    tasks[i].schedule_time += tasks[i].interval;
                }
            }
        }
        sleep(1); // Check every second
    }
}

void display_menu() {
    printf("Futuristic Task Scheduler\n");
    printf("1. Add Task\n");
    printf("2. List Tasks\n");
    printf("3. Start Scheduling\n");
    printf("4. Exit\n");
}

int main() {
    while (1) {
        display_menu();
        char choice[BUFFER_LENGTH];
        printf("Enter your choice: ");
        fgets(choice, BUFFER_LENGTH, stdin);
        switch (atoi(choice)) {
            case 1: {
                char name[NAME_LENGTH];
                char time_input[BUFFER_LENGTH];
                time_t schedule_time;
                int interval, repeat;

                printf("Enter task name: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove new line
                
                printf("Enter schedule time as UNIX timestamp: ");
                fgets(time_input, BUFFER_LENGTH, stdin);
                schedule_time = (time_t) atoi(time_input);

                printf("Enter interval in seconds: ");
                fgets(time_input, BUFFER_LENGTH, stdin);
                interval = atoi(time_input);

                printf("Enter repeat count (-1 for infinite): ");
                fgets(time_input, BUFFER_LENGTH, stdin);
                repeat = atoi(time_input);

                add_task(name, schedule_time, interval, repeat);
                break;
            }
            case 2:
                list_tasks();
                break;
            case 3:
                task_scheduler();
                break;
            case 4:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please choose again.\n");
        }
    }
    return 0;
}