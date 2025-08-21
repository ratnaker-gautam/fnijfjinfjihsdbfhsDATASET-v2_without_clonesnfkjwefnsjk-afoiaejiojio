//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100
#define TASK_LENGTH 256

typedef struct {
    char tasks[MAX_TASKS][TASK_LENGTH];
    int count;
} ToDoList;

void displayTasks(ToDoList *list) {
    if (list->count == 0) {
        printf("🌼 Your to-do list is empty! Add some tasks to bring joy to your day! 🌼\n");
    } else {
        printf("✨ Here are your delightful tasks: ✨\n");
        for (int i = 0; i < list->count; i++) {
            printf("%d. %s\n", i + 1, list->tasks[i]);
        }
        printf("🌟 Keep going! 📅\n");
    }
}

void addTask(ToDoList *list, const char *task) {
    if (list->count < MAX_TASKS) {
        strncpy(list->tasks[list->count], task, TASK_LENGTH);
        list->count++;
        printf("🎉 Great job! You've added a new task: \"%s\" 🎉\n", task);
    } else {
        printf("🚫 Oh no! Your to-do list is full! 🚫\n");
    }
}

void removeTask(ToDoList *list, int index) {
    if (index >= 0 && index < list->count) {
        printf("🗑️ You've removed the task: \"%s\" 🗑️\n", list->tasks[index]);
        for (int i = index; i < list->count - 1; i++) {
            strncpy(list->tasks[i], list->tasks[i + 1], TASK_LENGTH);
        }
        list->count--;
    } else {
        printf("❌ Oops! That's not a valid task number. Try again! ❌\n");
    }
}

void showMenu(void) {
    printf("🌈 Welcome to Your Happy To-Do List! 🌈\n");
    printf("1. View tasks\n");
    printf("2. Add a task\n");
    printf("3. Remove a task\n");
    printf("4. Exit\n");
}

int main(void) {
    ToDoList myList;
    myList.count = 0;
    int choice;
    char task[TASK_LENGTH];

    while (1) {
        showMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character

        switch (choice) {
            case 1:
                displayTasks(&myList);
                break;
            case 2:
                printf("Enter a new task: ");
                fgets(task, TASK_LENGTH, stdin);
                task[strcspn(task, "\n")] = 0; // Remove newline character
                addTask(&myList, task);
                break;
            case 3:
                printf("Enter the task number to remove: ");
                int taskNum;
                scanf("%d", &taskNum);
                removeTask(&myList, taskNum - 1);
                break;
            case 4:
                printf("👋 Thank you for using the Happy To-Do List! Bye for now! 👋\n");
                return 0;
            default:
                printf("⚠️ Invalid choice! Please try again. ⚠️\n");
        }
        printf("\n");
    }

    return 0;
}