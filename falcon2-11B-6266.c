//Falcon2-11B DATASET v1.0 Category: Queue Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* createNode(int data) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

int main() {
    Node* head = NULL;
    Node* tail = NULL;
    Node* current = NULL;

    int choice = 0;

    while (choice!= 4) {
        printf("1. Enqueue\n2. Dequeue\n3. Display Queue\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int data;
                printf("Enter data to enqueue: ");
                scanf("%d", &data);

                if (head == NULL) {
                    head = tail = createNode(data);
                } else {
                    tail->next = createNode(data);
                    tail = tail->next;
                }
                break;
            case 2:
                if (head == NULL) {
                    printf("Queue is empty.\n");
                } else {
                    int data;
                    printf("Enter data to dequeue: ");
                    scanf("%d", &data);

                    Node* temp = head;
                    head = head->next;
                    if (head == NULL) {
                        tail = temp;
                    }
                    free(temp);
                }
                break;
            case 3:
                current = head;
                while (current!= NULL) {
                    printf("%d ", current->data);
                    current = current->next;
                }
                break;
            case 4:
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}