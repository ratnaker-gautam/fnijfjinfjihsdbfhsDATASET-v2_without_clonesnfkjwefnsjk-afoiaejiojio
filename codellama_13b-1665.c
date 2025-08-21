//Code Llama-13B DATASET v1.0 Category: Linked list operations ; Style: Romeo and Juliet
#include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    // Define a structure for a node in the linked list
    struct Node {
        char* name;
        struct Node* next;
    };

    // Define a structure for the linked list
    struct LinkedList {
        struct Node* head;
        struct Node* tail;
        int size;
    };

    // Function to create a new node
    struct Node* createNode(char* name) {
        struct Node* node = malloc(sizeof(struct Node));
        node->name = name;
        node->next = NULL;
        return node;
    }

    // Function to add a node to the linked list
    void addNode(struct LinkedList* list, char* name) {
        struct Node* node = createNode(name);
        if (list->head == NULL) {
            list->head = node;
            list->tail = node;
        } else {
            list->tail->next = node;
            list->tail = node;
        }
        list->size++;
    }

    // Function to remove a node from the linked list
    void removeNode(struct LinkedList* list, char* name) {
        struct Node* current = list->head;
        struct Node* previous = NULL;
        while (current != NULL && strcmp(current->name, name) != 0) {
            previous = current;
            current = current->next;
        }
        if (current == NULL) {
            printf("Node not found\n");
            return;
        }
        if (previous == NULL) {
            list->head = current->next;
        } else {
            previous->next = current->next;
        }
        free(current);
        list->size--;
    }

    // Function to print the linked list
    void printList(struct LinkedList* list) {
        struct Node* current = list->head;
        while (current != NULL) {
            printf("%s\n", current->name);
            current = current->next;
        }
    }

    int main() {
        // Create a new linked list
        struct LinkedList* list = malloc(sizeof(struct LinkedList));
        list->head = NULL;
        list->tail = NULL;
        list->size = 0;

        // Add some nodes to the linked list
        addNode(list, "Romeo");
        addNode(list, "Juliet");
        addNode(list, "Tybalt");
        addNode(list, "Capulet");
        addNode(list, "Montague");

        // Remove a node from the linked list
        removeNode(list, "Tybalt");

        // Print the linked list
        printList(list);

        // Free the linked list
        free(list);

        return 0;
    }