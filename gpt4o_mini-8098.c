//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASK_LENGTH 256
#define MAX_TASKS 100
#define FILENAME "tasks.txt"

typedef struct {
    char tasks[MAX_TASKS][MAX_TASK_LENGTH];
    int count;
} TaskList;

void loadTasks(TaskList *taskList) {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        printf("No existing tasks found. Starting with an empty list.\n");
        taskList->count = 0;
        return;
    }
    
    taskList->count = 0;
    while (fgets(taskList->tasks[taskList->count], MAX_TASK_LENGTH, file) && taskList->count < MAX_TASKS) {
        taskList->tasks[taskList->count][strcspn(taskList->tasks[taskList->count], "\n")] = 0; // Remove newline
        taskList->count++;
    }
    fclose(file);
    printf("Tasks loaded: %d\n", taskList->count);
}

void saveTasks(TaskList *taskList) {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        perror("Error opening file for saving tasks");
        return;
    }
    
    for (int i = 0; i < taskList->count; i++) {
        fprintf(file, "%s\n", taskList->tasks[i]);
    }
    fclose(file);
    printf("Tasks saved.\n");
}

void addTask(TaskList *taskList) {
    if (taskList->count >= MAX_TASKS) {
        printf("Unable to add task. Task list is full.\n");
        return;
    }

    char task[MAX_TASK_LENGTH];
    printf("Enter the task: ");
    fgets(task, MAX_TASK_LENGTH, stdin);
    task[strcspn(task, "\n")] = 0; // Remove newline

    strcpy(taskList->tasks[taskList->count], task);
    taskList->count++;
    printf("Task added: %s\n", task);
}

void viewTasks(TaskList *taskList) {
    if (taskList->count == 0) {
        printf("No tasks available.\n");
        return;
    }

    printf("Tasks:\n");
    for (int i = 0; i < taskList->count; i++) {
        printf("%d. %s\n", i + 1, taskList->tasks[i]);
    }
}

void deleteTask(TaskList *taskList) {
    int index;
    viewTasks(taskList);
    
    if (taskList->count == 0) {
        return;
    }

    printf("Enter the task number to delete: ");
    scanf("%d", &index);
    getchar(); // Consume newline character left by scanf

    if (index < 1 || index > taskList->count) {
        printf("Invalid task number.\n");
        return;
    }

    // Shift tasks to fill the gap
    for (int i = index - 1; i < taskList->count - 1; i++) {
        strcpy(taskList->tasks[i], taskList->tasks[i + 1]);
    }
    taskList->count--;
    printf("Task deleted.\n");
}

int main() {
    TaskList taskList;
    taskList.count = 0;
    loadTasks(&taskList);

    int choice;
    do {
        printf("\nTo-Do List Menu:\n");
        printf("1. Add Task\n");
        printf("2. View Tasks\n");
        printf("3. Delete Task\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character

        switch (choice) {
            case 1:
                addTask(&taskList);
                saveTasks(&taskList);
                break;
            case 2:
                viewTasks(&taskList);
                break;
            case 3:
                deleteTask(&taskList);
                saveTasks(&taskList);
                break;
            case 4:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 4);
    
    return 0;
}