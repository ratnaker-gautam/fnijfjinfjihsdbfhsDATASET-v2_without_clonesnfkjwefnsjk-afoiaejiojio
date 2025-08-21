//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// A custom task structure to represent a task to be scheduled
typedef struct {
    char *command;  // The command to execute
    int delay;     // The delay before executing the task (in seconds)
} Task;

// A custom linked list node to store tasks
typedef struct node {
    Task task;     // The task to store
    struct node *next;  // Pointer to the next node
} Node;

// A custom linked list to manage the scheduled tasks
typedef struct {
    Node *head;  // Pointer to the first node in the list
    Node *tail;  // Pointer to the last node in the list
} LinkedList;

// Function to create a new task
Task *createTask(char *command, int delay) {
    Task *task = malloc(sizeof(Task));  // Allocate memory for the task
    task->command = command;             // Set the command to execute
    task->delay = delay;                // Set the delay before execution
    return task;                        // Return the created task
}

// Function to add a task to the end of the linked list
void addTask(LinkedList *list, Task *task) {
    Node *new_node = malloc(sizeof(Node));  // Allocate memory for the new node
    new_node->task = *task;                  // Set the node's task
    new_node->next = NULL;                  // Set the node's next pointer to NULL

    if (list->head == NULL) {              // If the list is empty
        list->head = new_node;            // Set the head and tail pointers to the new node
        list->tail = new_node;
    } else {                                // Otherwise
        list->tail->next = new_node;       // Set the next pointer of the tail node to the new node
        list->tail = new_node;             // Update the tail pointer to the new node
    }
}

// Function to execute a task
void executeTask(Task *task) {
    pid_t pid = fork();  // Create a child process

    if (pid == 0) {      // Child process
        execlp(task->command, task->command, NULL);  // Execute the command
        exit(0);                                  // Exit the child process
    } else if (pid > 0) {  // Parent process
        wait(NULL);  // Wait for the child process to finish
    } else {              // Error
        perror("Error creating child process");
    }
}

// Function to run the task scheduler
void runScheduler(LinkedList *list) {
    while (list->head != NULL) {     // While there are tasks in the list
        Task *task = &list->head->task;  // Get the task at the head of the list
        
        if (task->delay <= 0) {      // If the task's delay has expired
            executeTask(task);      // Execute the task
            removeTask(list, list->head);  // Remove the task from the list
        } else {                       // Otherwise
            sleep(1);                // Sleep for one second
            task->delay--;           // Decrement the task's delay
        }
    }
}

// Function to remove a task from the linked list
void removeTask(LinkedList *list, Node *node) {
    if (list->head == node) {      // If the node to remove is the head
        list->head = node->next;  // Set the head pointer to the next node
        if (list->head == NULL) {  // If the list is now empty
            list->tail = NULL;     // Set the tail pointer to NULL
        }
    } else {                       // Otherwise
        Node *prev = list->head;  // Set a pointer to the previous node
        while (prev->next != node) {  // Traverse the list to find the node to remove
            prev = prev->next;
        }
        prev->next = node->next;  // Set the previous node's next pointer to the next node
        if (node == list->tail) {  // If the node to remove is the tail
            list->tail = prev;    // Set the tail pointer to the previous node
        }
    }
    free(node);  // Free the memory allocated for the node
}

// Main function
int main() {
    // Create a new linked list to store the tasks
    LinkedList list = {NULL, NULL};

    // Add some tasks to the list
    addTask(&list, createTask("echo Hello, world!", 0));
    addTask(&list, createTask("sleep 5", 5));
    addTask(&list, createTask("echo Goodbye, world!", 10));

    // Run the task scheduler
    runScheduler(&list);

    return 0;
}