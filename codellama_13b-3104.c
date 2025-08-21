//Code Llama-13B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGGAGE 100

typedef struct {
    int id;
    char* name;
    char* address;
    int weight;
} Baggage;

typedef struct {
    Baggage baggage[MAX_BAGGAGE];
    int count;
} BaggageQueue;

void addBaggage(BaggageQueue* queue, Baggage baggage) {
    queue->baggage[queue->count] = baggage;
    queue->count++;
}

void removeBaggage(BaggageQueue* queue) {
    queue->count--;
}

void displayBaggage(Baggage baggage) {
    printf("Baggage ID: %d\n", baggage.id);
    printf("Baggage Name: %s\n", baggage.name);
    printf("Baggage Address: %s\n", baggage.address);
    printf("Baggage Weight: %d\n", baggage.weight);
}

void sortBaggage(BaggageQueue* queue) {
    int i, j;
    Baggage temp;
    for (i = 0; i < queue->count - 1; i++) {
        for (j = i + 1; j < queue->count; j++) {
            if (queue->baggage[i].weight > queue->baggage[j].weight) {
                temp = queue->baggage[i];
                queue->baggage[i] = queue->baggage[j];
                queue->baggage[j] = temp;
            }
        }
    }
}

int main() {
    BaggageQueue queue;
    queue.count = 0;

    Baggage baggage1 = {1, "John Doe", "123 Main St", 20};
    Baggage baggage2 = {2, "Jane Doe", "456 Elm St", 15};
    Baggage baggage3 = {3, "Bob Smith", "789 Oak St", 30};

    addBaggage(&queue, baggage1);
    addBaggage(&queue, baggage2);
    addBaggage(&queue, baggage3);

    displayBaggage(queue.baggage[0]);
    displayBaggage(queue.baggage[1]);
    displayBaggage(queue.baggage[2]);

    sortBaggage(&queue);

    displayBaggage(queue.baggage[0]);
    displayBaggage(queue.baggage[1]);
    displayBaggage(queue.baggage[2]);

    removeBaggage(&queue);

    displayBaggage(queue.baggage[0]);
    displayBaggage(queue.baggage[1]);

    return 0;
}