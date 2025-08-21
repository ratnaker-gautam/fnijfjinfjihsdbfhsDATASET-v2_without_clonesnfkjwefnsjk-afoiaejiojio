//GPT-4o-mini DATASET v1.0 Category: Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100
#define TASK_LEN 256

typedef struct {
    char tasks[MAX_TASKS][TASK_LEN];
    int count;
} TaskManager;

void init(TaskManager *tm) {
    tm->count = 0;
}

void add_task(TaskManager *tm, const char *task) {
    if (tm->count < MAX_TASKS) {
        strncpy(tm->tasks[tm->count], task, TASK_LEN);
        tm->tasks[tm->count][TASK_LEN - 1] = '\0'; // ensure null-termination
        tm->count++;
        printf("Task added: %s\n", task);
    } else {
        printf("Max tasks limit reached. Can't add more.\n");
    }
}

void remove_task(TaskManager *tm, int task_number) {
    if (task_number < 1 || task_number > tm->count) {
        printf("Invalid task number. Please enter a valid number between 1 and %d.\n", tm->count);
        return;
    }
    printf("Removing task: %s\n", tm->tasks[task_number - 1]);
    for (int i = task_number - 1; i < tm->count - 1; i++) {
        strncpy(tm->tasks[i], tm->tasks[i + 1], TASK_LEN);
    }
    tm->count--;
}

void display_tasks(TaskManager *tm) {
    if (tm->count == 0) {
        printf("No tasks in the list.\n");
        return;
    }
    printf("Current Tasks:\n");
    for (int i = 0; i < tm->count; i++) {
        printf("%d. %s\n", i + 1, tm->tasks[i]);
    }
}

void display_menu() {
    printf("\nTask Manager Menu:\n");
    printf("1. Add task\n");
    printf("2. Remove task\n");
    printf("3. Display tasks\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    TaskManager tm;
    char task[TASK_LEN];
    int choice;
    init(&tm);

    while (1) {
        display_menu();
        scanf("%d", &choice);
        getchar(); // to consume the newline character after choice input

        switch (choice) {
            case 1:
                printf("Enter task description: ");
                fgets(task, sizeof(task), stdin);
                task[strcspn(task, "\n")] = 0; // remove newline character
                add_task(&tm, task);
                break;

            case 2:
                printf("Enter task number to remove: ");
                int task_number;
                scanf("%d", &task_number);
                remove_task(&tm, task_number);
                break;

            case 3:
                display_tasks(&tm);
                break;

            case 4:
                printf("Exiting Task Manager. Goodbye!\n");
                exit(0);

            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    
    return 0;
}