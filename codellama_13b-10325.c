//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: recursive
// C Resume Parsing System

#include <stdio.h>
#include <string.h>

// Structure to represent a node in the linked list
struct Node {
    char *name;
    char *value;
    struct Node *next;
};

// Function to create a new node
struct Node *createNode(char *name, char *value) {
    struct Node *node = malloc(sizeof(struct Node));
    node->name = name;
    node->value = value;
    node->next = NULL;
    return node;
}

// Function to add a node to the end of the linked list
void addNode(struct Node **head, struct Node *node) {
    if (*head == NULL) {
        *head = node;
    } else {
        struct Node *temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = node;
    }
}

// Function to parse the resume and create a linked list of nodes
void parseResume(char *resume, struct Node **head) {
    char *line = strtok(resume, "\n");
    while (line != NULL) {
        // Skip empty lines and lines with only whitespace
        if (strlen(line) > 0 && strspn(line, " \t") != strlen(line)) {
            // Split the line into name and value
            char *name = strtok(line, ":");
            char *value = strtok(NULL, ":");
            // Create a new node and add it to the linked list
            addNode(head, createNode(name, value));
        }
        line = strtok(NULL, "\n");
    }
}

// Function to print the linked list
void printList(struct Node *head) {
    while (head != NULL) {
        printf("%s: %s\n", head->name, head->value);
        head = head->next;
    }
}

int main() {
    // Test resume
    char resume[] = "Name: John Doe\nEmail: johndoe@example.com\nPhone: 555-555-5555\nExperience: 10 years\nEducation: Bachelor's degree in Computer Science";

    // Parse the resume and create a linked list of nodes
    struct Node *head = NULL;
    parseResume(resume, &head);

    // Print the linked list
    printList(head);

    return 0;
}