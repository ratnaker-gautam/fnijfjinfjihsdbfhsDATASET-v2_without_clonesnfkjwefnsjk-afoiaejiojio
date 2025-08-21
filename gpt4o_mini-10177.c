//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 100
#define TASK_DESC_LEN 256

typedef struct {
    char description[TASK_DESC_LEN];
    time_t execution_time;
} Task;

typedef struct {
    Task *tasks[MAX_TASKS];
    int count;
} TaskScheduler;

void init_task_scheduler(TaskScheduler *scheduler) {
    scheduler->count = 0;
    for (int i = 0; i < MAX_TASKS; i++) {
        scheduler->tasks[i] = NULL;
    }
}

int add_task(TaskScheduler *scheduler, const char *description, time_t execution_time) {
    if (scheduler->count >= MAX_TASKS) {
        printf("Maximum number of tasks reached.\n");
        return -1;
    }

    Task *task = malloc(sizeof(Task));
    if (task == NULL) {
        perror("Failed to allocate memory for task.");
        return -1;
    }

    strncpy(task->description, description, TASK_DESC_LEN);
    task->description[TASK_DESC_LEN - 1] = '\0'; // Ensure null termination
    task->execution_time = execution_time;
    
    scheduler->tasks[scheduler->count++] = task;
    return 0;
}

void remove_task(TaskScheduler *scheduler, int index) {
    if (index < 0 || index >= scheduler->count) {
        printf("Invalid task index!\n");
        return;
    }
    free(scheduler->tasks[index]);
    for (int i = index; i < scheduler->count - 1; i++) {
        scheduler->tasks[i] = scheduler->tasks[i + 1];
    }
    scheduler->tasks[--scheduler->count] = NULL;
}

void list_tasks(const TaskScheduler *scheduler) {
    printf("Scheduled Tasks:\n");
    for (int i = 0; i < scheduler->count; i++) {
        printf("Task %d: %s at %s", i + 1, scheduler->tasks[i]->description,
               ctime(&(scheduler->tasks[i]->execution_time)));
    }
}

void execute_due_tasks(TaskScheduler *scheduler) {
    time_t now = time(NULL);
    for (int i = 0; i < scheduler->count; i++) {
        if (difftime(scheduler->tasks[i]->execution_time, now) <= 0) {
            printf("Executing task: %s\n", scheduler->tasks[i]->description);
            remove_task(scheduler, i);
            i--; // Adjust index after removal
        }
    }
}

void cleanup_scheduler(TaskScheduler *scheduler) {
    for (int i = 0; i < scheduler->count; i++) {
        free(scheduler->tasks[i]);
    }
}

int main() {
    TaskScheduler scheduler;
    init_task_scheduler(&scheduler);
    
    int choice;
    char task_desc[TASK_DESC_LEN];
    time_t execution_time;

    while (1) {
        printf("\nTask Scheduler Menu:\n");
        printf("1. Add Task\n");
        printf("2. List Tasks\n");
        printf("3. Execute Due Tasks\n");
        printf("4. Remove Task\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                printf("Enter task description: ");
                fgets(task_desc, TASK_DESC_LEN, stdin);
                task_desc[strcspn(task_desc, "\n")] = '\0'; // Remove newline
                
                printf("Enter execution time (in seconds from now): ");
                scanf("%ld", &execution_time);
                execution_time += time(NULL); // Set actual time
                
                add_task(&scheduler, task_desc, execution_time);
                break;

            case 2:
                list_tasks(&scheduler);
                break;

            case 3:
                execute_due_tasks(&scheduler);
                break;

            case 4:
                printf("Enter task index to remove: ");
                int index;
                scanf("%d", &index);
                remove_task(&scheduler, index - 1); // Convert to 0 based index
                break;

            case 5:
                cleanup_scheduler(&scheduler);
                exit(0);
            
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}