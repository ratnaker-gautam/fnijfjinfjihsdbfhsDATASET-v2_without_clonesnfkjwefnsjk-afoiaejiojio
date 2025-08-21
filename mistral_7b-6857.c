//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Macros for easier use of common types and functions
#define BOOL int
#define TRUE 1
#define FALSE 0
#define SIZE 100
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define SWAP(a, b) do { t = (a); (a) = (b); (b) = t; } while (0)

// Struct for mailing list node
typedef struct node {
    char name[50];
    char email[100];
    struct node *next;
} Node;

// Global variables
Node *head = NULL;
Node *tail = NULL;
int size = 0;

// Function to add a new node to the mailing list
void add_node(char *name, char *email) {
    Node *new_node = (Node *) malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Memory error!\n");
        return;
    }
    strcpy(new_node->name, name);
    strcpy(new_node->email, email);
    new_node->next = NULL;
    if (head == NULL) {
        head = new_node;
        tail = new_node;
    } else {
        tail->next = new_node;
        tail = new_node;
    }
    size++;
}

// Function to remove a node from the mailing list by name
void remove_node(char *name) {
    Node *current = head;
    Node *previous = NULL;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            if (previous == NULL) {
                head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            size--;
            return;
        }
        previous = current;
        current = current->next;
    }
    printf("Name not found!\n");
}

// Function to display the mailing list
void display_list() {
    Node *current = head;
    while (current != NULL) {
        printf("%s (%s)\n", current->name, current->email);
        current = current->next;
    }
}

int main() {
    add_node("Alice", "alice@example.com");
    add_node("Bob", "bob@example.com");
    add_node("Charlie", "charlie@example.com");

    display_list();

    remove_node("Bob");

    display_list();

    return 0;
}