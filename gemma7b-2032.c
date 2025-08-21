//Gemma-7B DATASET v1.0 Category: File system simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of files in the system
#define MAX_FILES 10

// Define the file structure
typedef struct file {
    char *name;
    struct file *next;
} file;

// Create a linked list of files
file *head = NULL;

// Function to insert a new file into the linked list
void insert_file(char *name) {
    file *new_file = malloc(sizeof(file));
    new_file->name = strdup(name);
    new_file->next = NULL;

    if (head == NULL) {
        head = new_file;
    } else {
        head->next = new_file;
        head = new_file;
    }
}

// Function to search for a file in the linked list
file *search_file(char *name) {
    file *current = head;

    while (current) {
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    }

    return NULL;
}

// Function to delete a file from the linked list
void delete_file(char *name) {
    file *current = head;
    file *previous = NULL;

    while (current) {
        if (strcmp(current->name, name) == 0) {
            if (previous) {
                previous->next = current->next;
            } else {
                head = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }

    return NULL;
}

int main() {
    insert_file("a.txt");
    insert_file("b.txt");
    insert_file("c.txt");

    file *file_ptr = search_file("b.txt");

    if (file_ptr) {
        printf("File found: %s\n", file_ptr->name);
        delete_file("b.txt");
        file_ptr = search_file("b.txt");

        if (file_ptr == NULL) {
            printf("File not found: %s\n", "b.txt");
        }
    }

    return 0;
}