//Falcon-180B DATASET v1.0 Category: Building a XML Parser ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 100

// Node structure definition
typedef struct _node {
    char* name;
    char* value;
    struct _node* next;
} node_t;

// Function declarations
void add_element(node_t** head, char* name, char* value);
void print_elements(node_t* head);
void free_elements(node_t* head);

// Main function
int main() {
    FILE* file = fopen("example.xml", "r");
    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        return 1;
    }

    char* line = NULL;
    size_t len = 0;
    ssize_t read;
    node_t* head = NULL;

    // Read file line by line
    while ((read = getline(&line, &len, file))!= -1) {
        // Add elements to linked list
        char* name = NULL;
        char* value = NULL;
        char* token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (strcmp(token, "<") == 0) {
                if (name!= NULL && value!= NULL) {
                    add_element(&head, name, value);
                    name = NULL;
                    value = NULL;
                }
                token = strtok(NULL, " \t\r\n");
                continue;
            }
            if (strcmp(token, ">") == 0) {
                break;
            }
            if (name == NULL) {
                name = strdup(token);
            } else if (value == NULL) {
                value = strdup(token);
            }
            token = strtok(NULL, " \t\r\n");
        }
    }

    // Print elements
    printf("Elements:\n");
    print_elements(head);

    // Free elements
    free_elements(head);

    // Close file
    fclose(file);

    return 0;
}

// Add element to linked list
void add_element(node_t** head, char* name, char* value) {
    node_t* new_node = (node_t*)malloc(sizeof(node_t));
    if (new_node == NULL) {
        printf("Error: Unable to allocate memory.\n");
        return;
    }
    new_node->name = strdup(name);
    new_node->value = strdup(value);
    new_node->next = *head;
    *head = new_node;
}

// Print elements in linked list
void print_elements(node_t* head) {
    while (head!= NULL) {
        printf("Name: %s\nValue: %s\n", head->name, head->value);
        head = head->next;
    }
}

// Free elements in linked list
void free_elements(node_t* head) {
    while (head!= NULL) {
        free(head->name);
        free(head->value);
        node_t* temp = head;
        head = head->next;
        free(temp);
    }
}