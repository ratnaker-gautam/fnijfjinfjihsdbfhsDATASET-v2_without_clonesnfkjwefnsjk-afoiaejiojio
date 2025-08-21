//Falcon-180B DATASET v1.0 Category: Recursive ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

typedef struct {
    int data;
    struct node* next;
} node;

node* createNode(int data) {
    node* newNode = (node*)malloc(sizeof(node));
    if (newNode == NULL) {
        printf("Memory error\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void addNode(node** head, int data) {
    node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    node* temp = *head;
    while (temp->next!= NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void printList(node* head) {
    node* temp = head;
    while (temp!= NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    node* head = NULL;
    int i, num;
    printf("Enter the number of integers: ");
    scanf("%d", &num);
    for (i = 0; i < num; i++) {
        int data = rand() % MAX_SIZE;
        addNode(&head, data);
    }
    printf("Sorted list:\n");
    sortList(&head);
    printList(head);
    return 0;
}

void sortList(node** head) {
    node* temp = *head;
    node* prev = NULL;
    while (temp!= NULL) {
        while (prev!= NULL && prev->data > temp->data) {
            node* next = prev->next;
            prev->next = temp;
            temp = next;
        }
        prev = temp;
        temp = temp->next;
    }
    *head = prev;
}