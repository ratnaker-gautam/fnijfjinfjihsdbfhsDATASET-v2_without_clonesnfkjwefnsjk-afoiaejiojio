//Falcon2-11B DATASET v1.0 Category: Linked list operations ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

struct Student {
    int id;
    char name[100];
};

typedef struct Student Student;

struct Node {
    Student data;
    struct Node* next;
};

typedef struct Node Node;

Node* createNode(Student data) {
    Node* node = (Node*) malloc(sizeof(Node));
    node->data = data;
    node->next = NULL;
    return node;
}

Node* addNode(Node* head, Student data) {
    Node* newNode = createNode(data);
    newNode->next = head;
    return newNode;
}

void printList(Node* head) {
    Node* current = head;
    while (current!= NULL) {
        printf("%d: %s\n", current->data.id, current->data.name);
        current = current->next;
    }
}

int main() {
    Node* head = NULL;
    addNode(head, (Student){1, "Alice"});
    addNode(head, (Student){2, "Bob"});
    addNode(head, (Student){3, "Charlie"});
    printList(head);

    removeNode(head, 2);
    printList(head);

    findNode(head, 2);

    return 0;
}

void removeNode(Node* head, int id) {
    Node* current = head;
    Node* prev = NULL;

    while (current!= NULL && current->data.id!= id) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Student with ID %d not found.\n", id);
        return;
    }

    if (prev == NULL) {
        head = current->next;
    } else {
        prev->next = current->next;
    }

    free(current);
}

void findNode(Node* head, int id) {
    Node* current = head;

    while (current!= NULL && current->data.id!= id) {
        current = current->next;
    }

    if (current == NULL) {
        printf("Student with ID %d not found.\n", id);
        return;
    }

    printf("Found student with ID %d: %s\n", id, current->data.name);
}