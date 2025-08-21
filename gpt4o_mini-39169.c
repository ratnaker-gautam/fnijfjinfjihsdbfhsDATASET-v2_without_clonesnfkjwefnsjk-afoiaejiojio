//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100
#define TASK_LENGTH 256
#define FILE_NAME "tasks.txt"

typedef struct {
    char tasks[MAX_TASKS][TASK_LENGTH];
    int count;
} TaskManager;

void loadTasks(TaskManager *tm) {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        printf("No previous tasks found. Starting fresh!\n");
        tm->count = 0;
        return;
    }

    while (fgets(tm->tasks[tm->count], TASK_LENGTH, file) && tm->count < MAX_TASKS) {
        tm->tasks[tm->count][strcspn(tm->tasks[tm->count], "\n")] = 0; // Remove newline
        tm->count++;
    }
    fclose(file);
}

void saveTasks(TaskManager *tm) {
    FILE *file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        perror("Failed to save tasks");
        return;
    }

    for (int i = 0; i < tm->count; i++) {
        fprintf(file, "%s\n", tm->tasks[i]);
    }
    fclose(file);
}

void addTask(TaskManager *tm, const char *task) {
    if (tm->count < MAX_TASKS) {
        strncpy(tm->tasks[tm->count], task, TASK_LENGTH);
        tm->count++;
        printf("Task added: '%s'\n", task);
    } else {
        printf("Task list is full! Cannot add more tasks.\n");
    }
}

void removeTask(TaskManager *tm, int index) {
    if (index < 0 || index >= tm->count) {
        printf("Invalid task index!\n");
        return;
    }

    for (int i = index; i < tm->count - 1; i++) {
        strcpy(tm->tasks[i], tm->tasks[i + 1]);
    }
    tm->count--;
    printf("Task removed!\n");
}

void displayTasks(TaskManager *tm) {
    if (tm->count == 0) {
        printf("No tasks available.\n");
        return;
    }

    printf("Tasks:\n");
    for (int i = 0; i < tm->count; i++) {
        printf("%d: %s\n", i, tm->tasks[i]);
    }
}

void searchTask(TaskManager *tm, const char *keyword) {
    printf("Search results for '%s':\n", keyword);
    int found = 0;
    for (int i = 0; i < tm->count; i++) {
        if (strstr(tm->tasks[i], keyword) != NULL) {
            printf("%d: %s\n", i, tm->tasks[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("No tasks found with the keyword: '%s'\n", keyword);
    }
}

void displayMenu() {
    printf("\n===== Task Manager =====\n");
    printf("1. Add Task\n");
    printf("2. Remove Task\n");
    printf("3. Display Tasks\n");
    printf("4. Search Task\n");
    printf("5. Exit\n");
    printf("========================\n");
    printf("Choose an option: ");
}

int main() {
    TaskManager tm;
    tm.count = 0;

    loadTasks(&tm);

    int choice;
    char buffer[TASK_LENGTH];

    do {
        displayMenu();
        scanf("%d", &choice);
        getchar();  // consume newline character left by scanf

        switch (choice) {
            case 1:
                printf("Enter task: ");
                fgets(buffer, TASK_LENGTH, stdin);
                buffer[strcspn(buffer, "\n")] = 0; // Remove newline
                addTask(&tm, buffer);
                saveTasks(&tm);
                break;
            case 2:
                displayTasks(&tm);
                printf("Enter task index to remove: ");
                int index;
                scanf("%d", &index);
                removeTask(&tm, index);
                saveTasks(&tm);
                break;
            case 3:
                displayTasks(&tm);
                break;
            case 4:
                printf("Enter keyword to search: ");
                fgets(buffer, TASK_LENGTH, stdin);
                buffer[strcspn(buffer, "\n")] = 0; // Remove newline
                searchTask(&tm, buffer);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}