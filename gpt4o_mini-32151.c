//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100
#define TASK_LENGTH 256

typedef struct {
    char tasks[MAX_TASKS][TASK_LENGTH];
    int count;
} TodoList;

void addTask(TodoList *list, const char *task) {
    if (list->count < MAX_TASKS) {
        strncpy(list->tasks[list->count], task, TASK_LENGTH);
        list->count++;
        printf("Task added: %s\n", task);
    } else {
        printf("Task list is full!\n");
    }
}

void viewTasks(const TodoList *list) {
    if (list->count == 0) {
        printf("No tasks in the list.\n");
        return;
    }
    printf("Your To-Do List:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d. %s\n", i + 1, list->tasks[i]);
    }
}

void deleteTask(TodoList *list, int index) {
    if (index < 1 || index > list->count) {
        printf("Invalid task number!\n");
        return;
    }
    for (int i = index - 1; i < list->count - 1; i++) {
        strncpy(list->tasks[i], list->tasks[i + 1], TASK_LENGTH);
    }
    list->count--;
    printf("Task %d deleted.\n", index);
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}

int main() {
    TodoList list = { .count = 0 };
    int choice;
    char task[TASK_LENGTH];
    
    while (1) {
        clearScreen();
        printf("To-Do List Application\n");
        printf("1. Add Task\n");
        printf("2. View Tasks\n");
        printf("3. Delete Task\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        
        scanf("%d", &choice);
        getchar(); // clear newline from input buffer

        switch (choice) {
            case 1:
                printf("Enter a task: ");
                fgets(task, TASK_LENGTH, stdin);
                task[strcspn(task, "\n")] = 0; // remove newline character
                addTask(&list, task);
                break;
            case 2:
                viewTasks(&list);
                printf("Press ENTER to continue...");
                getchar(); // wait for user input
                break;
            case 3:
                printf("Enter task number to delete: ");
                int taskNumber;
                scanf("%d", &taskNumber);
                deleteTask(&list, taskNumber);
                printf("Press ENTER to continue...");
                getchar(); // wait for user input
                break;
            case 4:
                printf("Exiting the application. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                printf("Press ENTER to continue...");
                getchar(); // wait for user input
        }
    }
    
    return 0;
}