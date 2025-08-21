//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0

// Node structure for linked list
typedef struct node {
    char *data;
    struct node *next;
} Node;

// Function prototypes
Node* createNode(char *data);
Node* addNode(Node *head, char *data);
void printList(Node *head);
void freeList(Node *head);

int main() {
    char input[1000];
    char *token;
    Node *head = NULL;

    printf("Enter HTML code: ");
    fgets(input, sizeof(input), stdin);

    // Tokenize input
    token = strtok(input, " \n\r\t");
    while (token!= NULL) {
        if (strcmp(token, "<") == 0) {
            Node *newNode = createNode(token);
            head = addNode(head, newNode->data);
        } else if (strcmp(token, ">") == 0) {
            Node *newNode = createNode(token);
            head = addNode(head, newNode->data);
        } else {
            Node *newNode = createNode(token);
            head = addNode(head, newNode->data);
        }
        token = strtok(NULL, " \n\r\t");
    }

    // Print linked list
    printf("Original HTML code:\n");
    printList(head);

    // Free memory
    freeList(head);

    return 0;
}

Node* createNode(char *data) {
    Node *newNode = (Node*) malloc(sizeof(Node));
    newNode->data = strdup(data);
    newNode->next = NULL;
    return newNode;
}

Node* addNode(Node *head, char *data) {
    Node *newNode = createNode(data);
    if (head == NULL) {
        head = newNode;
    } else {
        Node *currNode = head;
        while (currNode->next!= NULL) {
            currNode = currNode->next;
        }
        currNode->next = newNode;
    }
    return head;
}

void printList(Node *head) {
    Node *currNode = head;
    while (currNode!= NULL) {
        printf("%s ", currNode->data);
        currNode = currNode->next;
    }
    printf("\n");
}

void freeList(Node *head) {
    Node *currNode = head;
    while (currNode!= NULL) {
        Node *tempNode = currNode;
        currNode = currNode->next;
        free(tempNode->data);
        free(tempNode);
    }
}