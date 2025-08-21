//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_TASKS 10
#define MAX_MESSAGE_LENGTH 100

typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    time_t execute_time;
} Task;

void add_task(Task tasks[], int *task_count, char *message, int delay) {
    if (*task_count >= MAX_TASKS) {
        printf("Task list is full! Cannot add more tasks.\n");
        return;
    }

    strcpy(tasks[*task_count].message, message);
    tasks[*task_count].execute_time = time(NULL) + delay;
    (*task_count)++;
    printf("Task added: '%s' will run in %d seconds.\n", message, delay);
}

void run_tasks(Task tasks[], int *task_count) {
    time_t current_time = time(NULL);
    for (int i = 0; i < *task_count; i++) {
        if (current_time >= tasks[i].execute_time) {
            printf("Running task: %s\n", tasks[i].message);
            // Shift tasks down and decrease the count
            for (int j = i; j < *task_count - 1; j++) {
                tasks[j] = tasks[j + 1];
            }
            (*task_count)--;
            i--; // Check the current index again after shifting
        }
    }
}

void show_tasks(Task tasks[], int task_count) {
    if (task_count == 0) {
        printf("No tasks scheduled.\n");
        return;
    }

    printf("Scheduled Tasks:\n");
    for (int i = 0; i < task_count; i++) {
        printf("%d: '%s' (executes in %ld seconds)\n", i + 1, tasks[i].message,
               tasks[i].execute_time - time(NULL));
    }
}

int main() {
    Task tasks[MAX_TASKS];
    int task_count = 0;
    char command[256];
    char message[MAX_MESSAGE_LENGTH];
    int delay;

    printf("==== Welcome to Retro Task Scheduler ====\n");
    while (1) {
        printf("\nEnter command (add, show, run, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Strip newline

        if (strcmp(command, "add") == 0) {
            printf("Enter task message: ");
            fgets(message, sizeof(message), stdin);
            message[strcspn(message, "\n")] = 0; // Strip newline
            printf("Enter delay in seconds: ");
            scanf("%d", &delay);
            getchar(); // Consume newline

            add_task(tasks, &task_count, message, delay);

        } else if (strcmp(command, "show") == 0) {
            show_tasks(tasks, task_count);

        } else if (strcmp(command, "run") == 0) {
            run_tasks(tasks, &task_count);

        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting program. Goodbye!\n");
            break;

        } else {
            printf("Unknown command! Try again.\n");
        }
    }

    return 0;
}