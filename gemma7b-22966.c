//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct Node {
    int x;
    int y;
    struct Node* next;
} Node;

Node* createNode(int x, int y) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->x = x;
    node->y = y;
    node->next = NULL;
    return node;
}

void insertNode(Node* head, int x, int y) {
    Node* newNode = createNode(x, y);
    if (head == NULL) {
        head = newNode;
    } else {
        Node* temp = head;
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

int findPath(Node* head, int x, int y) {
    if (head == NULL) {
        return 0;
    }
    if (head->x == x && head->y == y) {
        return 1;
    }
    int found = 0;
    insertNode(head, x, y);
    if (findPath(head, x - 1, y) || findPath(head, x + 1, y) || findPath(head, x, y - 1) || findPath(head, x, y + 1)) {
        found = 1;
    }
    return found;
}

int main() {
    Node* head = NULL;
    findPath(head, 1, 1);
    return 0;
}