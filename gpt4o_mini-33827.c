//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BAGS 10
#define MAX_BAG_LENGTH 20

typedef struct {
    char bags[MAX_BAGS][MAX_BAG_LENGTH];
    int front;
    int rear;
} Queue;

void initializeQueue(Queue *q) {
    q->front = 0;
    q->rear = 0;
}

int isFull(Queue *q) {
    return (q->rear + 1) % MAX_BAGS == q->front;
}

int isEmpty(Queue *q) {
    return q->front == q->rear;
}

void enqueue(Queue *q, const char *bag) {
    if (!isFull(q)) {
        strcpy(q->bags[q->rear], bag);
        q->rear = (q->rear + 1) % MAX_BAGS;
        printf("Bag %s loaded on conveyor.\n", bag);
    } else {
        printf("Conveyor is full! Cannot load bag %s.\n", bag);
    }
}

char *dequeue(Queue *q) {
    if (!isEmpty(q)) {
        char *bag = q->bags[q->front];
        q->front = (q->front + 1) % MAX_BAGS;
        printf("Bag %s unloaded from conveyor.\n", bag);
        return bag;
    } else {
        printf("Conveyor is empty! No bags to unload.\n");
        return NULL;
    }
}

void displayQueue(Queue *q) {
    if (isEmpty(q)) {
        printf("No bags on the conveyor.\n");
        return;
    }
    
    printf("Bags on conveyor: ");
    int i = q->front;
    while (i != q->rear) {
        printf("%s ", q->bags[i]);
        i = (i + 1) % MAX_BAGS;
    }
    printf("\n");
}

int main() {
    Queue conveyor;
    initializeQueue(&conveyor);
    
    char command[MAX_BAG_LENGTH];
    char bag[MAX_BAG_LENGTH];
    
    while (1) {
        printf("\nEnter command (load <bag>, unload, display, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character
        
        if (strncmp(command, "load ", 5) == 0) {
            strcpy(bag, command + 5);
            enqueue(&conveyor, bag);
        } 
        else if (strcmp(command, "unload") == 0) {
            dequeue(&conveyor);
        } 
        else if (strcmp(command, "display") == 0) {
            displayQueue(&conveyor);
        } 
        else if (strcmp(command, "exit") == 0) {
            printf("Exiting baggage handling simulation.\n");
            break;
        } 
        else {
            printf("Invalid command! Please try again.\n");
        }
        usleep(500000);  // Simulate time delay for the next action
    }
    
    return 0;
}