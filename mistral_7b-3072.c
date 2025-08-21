//MISTRAL-7B DATASET v1.0 Category: Linked list operations ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

void printList(Node* node);
Node* createNode(int data);
void addNode(Node** head, int data);
Node* findNode(Node* head, int data);
void deleteNode(Node** head, int data);

int main() {
    Node* head = NULL;
    int choice, data;

    while (1) {
        printf("\n1. Create node\n2. Insert node\n3. Delete node\n4. Display list\n5. Quit\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter data for new node: ");
                scanf("%d", &data);
                addNode(&head, data);
                break;
            case 2:
                printf("Enter data for node to be inserted: ");
                scanf("%d", &data);
                printf("Enter previous node's data: ");
                int prevData;
                scanf("%d", &prevData);
                addNodeAfter(&head, findNode(head, prevData), data);
                break;
            case 3:
                printf("Enter data of node to be deleted: ");
                scanf("%d", &data);
                deleteNode(&head, data);
                break;
            case 4:
                printList(head);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

void printList(Node* node) {
    while (node != NULL) {
        printf("%d -> ", node->data);
        node = node->next;
    }
    printf("NULL\n");
}

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void addNode(Node** head, int data) {
    Node* newNode = createNode(data);

    if (*head == NULL) {
        *head = newNode;
    } else {
        Node* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

Node* findNode(Node* head, int data) {
    Node* temp = head;

    while (temp != NULL && temp->data != data) {
        temp = temp->next;
    }

    return temp;
}

void addNodeAfter(Node** head, Node* prevNode, int data) {
    if (prevNode == NULL) {
        printf("The given previous node cannot be NULL\n");
        return;
    }

    Node* newNode = createNode(data);

    newNode->next = prevNode->next;
    prevNode->next = newNode;
}

void deleteNode(Node** head, int data) {
    Node* temp = *head, *prev;

    if (temp != NULL && temp->data == data) {
        *head = temp->next;
        free(temp);
        return;
    }

    while (temp != NULL && temp->data != data) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("The given data is not present in the list\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
}