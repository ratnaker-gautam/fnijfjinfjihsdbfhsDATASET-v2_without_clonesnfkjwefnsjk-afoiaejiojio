//Falcon-180B DATASET v1.0 Category: Database querying ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000

// Node structure for linked list
typedef struct node {
    int data;
    struct node* next;
} Node;

// Function to create a new node with given data
Node* newNode(int data) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->data = data;
    node->next = NULL;
    return node;
}

// Function to insert a new node at the end of the list
void insertAtEnd(Node** head, int data) {
    Node* node = newNode(data);
    Node* temp = *head;
    if (*head == NULL) {
        *head = node;
        return;
    }
    while (temp->next!= NULL) {
        temp = temp->next;
    }
    temp->next = node;
}

// Function to print the linked list
void printList(Node* head) {
    Node* temp = head;
    while (temp!= NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

// Function to query the database and return the result as a linked list
Node* queryDatabase(char* query) {
    Node* head = NULL;
    int i = 0;
    char* token = strtok(query, " ");
    while (token!= NULL) {
        if (i == 0) {
            head = newNode(atoi(token));
        } else {
            insertAtEnd(&head, atoi(token));
        }
        i++;
        token = strtok(NULL, " ");
    }
    return head;
}

int main() {
    // Example queries
    Node* result1 = queryDatabase("SELECT 1 2 3");
    printList(result1);

    Node* result2 = queryDatabase("SELECT 4 5 6");
    printList(result2);

    Node* result3 = queryDatabase("SELECT 7 8 9");
    printList(result3);

    return 0;
}