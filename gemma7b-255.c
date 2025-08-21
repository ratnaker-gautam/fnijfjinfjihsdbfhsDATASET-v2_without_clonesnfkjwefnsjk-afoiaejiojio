//Gemma-7B DATASET v1.0 Category: Data structures visualization ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 20

typedef struct Node {
    int data;
    struct Node* next;
} Node;

void visualize(Node* head) {
    system("clear");
    printf("-----------------------------------------\n");
    printf("Visualizing Linked List - %p\n", head);
    printf("-----------------------------------------\n");

    Node* current = head;
    while (current) {
        printf("%d ", current->data);
        current = current->next;
    }

    printf("\n");
}

int main() {
    srand(time(NULL));

    Node* head = NULL;
    for (int i = 0; i < MAX; i++) {
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->data = rand() % 100;
        newNode->next = head;
        head = newNode;
    }

    visualize(head);

    // Shuffle the list
    head = shuffle(head);

    visualize(head);

    return 0;
}

void shuffle(Node* head) {
    for (int i = 0; i < MAX; i++) {
        Node* current = head;
        Node* previous = NULL;
        while (current) {
            int r = rand() % MAX;
            Node* swap = current;
            current = current->next;
            if (previous) {
                previous->next = swap;
            } else {
                head = swap;
            }
            previous = swap;
        }
    }

    return head;
}