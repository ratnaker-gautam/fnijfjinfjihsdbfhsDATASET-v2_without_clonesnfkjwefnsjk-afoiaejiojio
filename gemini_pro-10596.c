//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    char* name;
    struct node* next;
};

// A puzzle-like function to create a new node with the given name.
struct node* makeNode(char* name) {
    struct node* new_node = malloc(sizeof(struct node));
    new_node->name = name;
    new_node->next = NULL;
    return new_node;
}

// A function to insert a new node into the library, maintaining alphabetical order.
void insertNode(struct node** head, struct node* new_node) {
    if (*head == NULL || strcmp((*head)->name, new_node->name) > 0) {
        new_node->next = *head;
        *head = new_node;
    } else {
        struct node* temp = *head;
        while (temp->next != NULL && strcmp(temp->next->name, new_node->name) < 0) {
            temp = temp->next;
        }
        new_node->next = temp->next;
        temp->next = new_node;
    }
}

// A function to print the names of all the tracks in the library.
void printLibrary(struct node* head) {
    struct node* temp = head;
    while (temp != NULL) {
        printf("%s\n", temp->name);
        temp = temp->next;
    }
}

// A function to free all the nodes in the library.
void freeLibrary(struct node* head) {
    struct node* temp = head;
    while (temp != NULL) {
        struct node* next = temp->next;
        free(temp->name);
        free(temp);
        temp = next;
    }
}

int main() {
    struct node* head = NULL;

    // Insert some tracks into the library.
    insertNode(&head, makeNode("Beethoven's Symphony No. 5"));
    insertNode(&head, makeNode("Moonlight Sonata"));
    insertNode(&head, makeNode("Für Elise"));
    insertNode(&head, makeNode("Eine kleine Nachtmusik"));
    insertNode(&head, makeNode("Clair de Lune"));

    // Print the names of all the tracks in the library.
    printLibrary(head);

    // Free the library.
    freeLibrary(head);

    return 0;
}