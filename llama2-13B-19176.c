//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_TASK_LENGTH 256
#define MAX_TODO_LIST_SIZE 10

// Structure to store a task
typedef struct {
    char name[MAX_TASK_LENGTH];
    char description[MAX_TASK_LENGTH];
    bool completed;
} task_t;

// Structure to store the todo list
typedef struct {
    task_t tasks[MAX_TODO_LIST_SIZE];
    int size;
} todo_list_t;

// Function to create a new task
void create_task(todo_list_t *list, char *name, char *description) {
    int i;

    // Check if the task already exists
    for (i = 0; i < list->size; i++) {
        if (strcmp(list->tasks[i].name, name) == 0) {
            printf("Task already exists.\n");
            return;
        }
    }

    // Allocate memory for the new task
    list->tasks[list->size] = (task_t) {
        .name = name,
        .description = description,
        .completed = false
    };
    list->size++;
}

// Function to read a task
task_t *read_task(todo_list_t *list, int index) {
    if (index < 0 || index >= list->size) {
        printf("Invalid index.\n");
        return NULL;
    }

    return &list->tasks[index];
}

// Function to update a task
void update_task(todo_list_t *list, int index, char *name, char *description) {
    task_t *task = read_task(list, index);
    if (task == NULL) {
        printf("Invalid index.\n");
        return;
    }

    strcpy(task->name, name);
    strcpy(task->description, description);
}

// Function to delete a task
void delete_task(todo_list_t *list, int index) {
    if (index < 0 || index >= list->size) {
        printf("Invalid index.\n");
        return;
    }

    // Remove the task from the list
    list->tasks[index] = list->tasks[list->size - 1];
    list->size--;
}

// Main function
int main() {
    todo_list_t list = {
        .size = 0,
        .tasks = malloc(MAX_TODO_LIST_SIZE * sizeof(task_t))
    };

    char name[MAX_TASK_LENGTH];
    char description[MAX_TASK_LENGTH];

    // Example usage
    create_task(&list, "Buy milk", "Don't forget to buy milk on the way home");
    create_task(&list, "Go to the gym", "Work on those abs");
    create_task(&list, "Call mom", "Schedule a call with mom");

    // Read a task
    task_t *task = read_task(&list, 1);
    printf("Task 1: %s %s\n", task->name, task->description);

    // Update a task
    update_task(&list, 1, "Buy eggs", "Don't forget to buy eggs");

    // Delete a task
    delete_task(&list, 2);

    // Print the updated list
    for (int i = 0; i < list.size; i++) {
        printf("%d: %s %s\n", i + 1, list.tasks[i].name, list.tasks[i].description);
    }

    free(list.tasks);
    return 0;
}