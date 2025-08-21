//Gemma-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

void insert(Node** head, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
        *head = newNode;
    }
}

void printList(Node* head) {
    while (head) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

int main() {
    Node* head = NULL;

    insert(&head, 10);
    insert(&head, 20);
    insert(&head, 30);
    insert(&head, 40);
    insert(&head, 50);

    printList(head);

    int k = 3;
    cluster(head, k);

    printList(head);

    return 0;
}

void cluster(Node* head, int k) {
    // Calculate the average of each group of k nodes
    Node* current = head;
    int i = 0;
    int sum = 0;
    int average = 0;
    int groups = 0;

    while (current) {
        sum += current->data;
        i++;
        current = current->next;

        if (i == k) {
            average = sum / k;
            insert(&head, average);
            groups++;
            sum = 0;
            i = 0;
        }
    }

    // If there are any remaining nodes, insert their average
    if (sum) {
        average = sum / groups;
        insert(&head, average);
    }
}