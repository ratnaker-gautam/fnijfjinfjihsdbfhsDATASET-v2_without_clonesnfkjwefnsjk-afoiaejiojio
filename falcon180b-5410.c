//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct Node {
    int x, y;
    struct Node *next;
} Node;

typedef struct Circuit {
    Node *start;
    Node *end;
} Circuit;

Circuit *createCircuit(int startX, int startY, int endX, int endY) {
    Node *start = (Node *) malloc(sizeof(Node));
    Node *end = (Node *) malloc(sizeof(Node));
    Circuit *circuit = (Circuit *) malloc(sizeof(Circuit));

    start->x = startX;
    start->y = startY;
    start->next = NULL;

    end->x = endX;
    end->y = endY;
    end->next = NULL;

    circuit->start = start;
    circuit->end = end;

    return circuit;
}

void addNode(Node **head, int x, int y) {
    Node *newNode = (Node *) malloc(sizeof(Node));
    newNode->x = x;
    newNode->y = y;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
        return;
    }

    Node *current = *head;
    while (current->next!= NULL) {
        current = current->next;
    }
    current->next = newNode;
}

int distance(int x1, int y1, int x2, int y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

int main() {
    Circuit *circuit = createCircuit(0, 0, 10, 10);
    addNode(&circuit->start, 5, 5);
    addNode(&circuit->start, 5, 10);
    addNode(&circuit->end, 10, 10);

    int totalDistance = 0;
    Node *current = circuit->start;
    while (current!= NULL) {
        int distanceToNext = distance(current->x, current->y, current->next->x, current->next->y);
        totalDistance += distanceToNext;
        current = current->next;
    }

    printf("Total circuit distance: %d\n", totalDistance);

    return 0;
}