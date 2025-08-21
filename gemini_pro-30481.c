//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_BAGS 1000
#define MAX_CONVEYOR_LENGTH 100

typedef struct Bag {
    int id;
    char *destination;
    int arrival_time;
    int departure_time;
} Bag;

typedef struct Conveyor {
    Bag *bags[MAX_CONVEYOR_LENGTH];
    int head;
    int tail;
    int length;
} Conveyor;

void conveyor_init(Conveyor *conveyor) {
    memset(conveyor, 0, sizeof(Conveyor));
    conveyor->length = MAX_CONVEYOR_LENGTH;
}

bool conveyor_is_empty(Conveyor *conveyor) {
    return conveyor->head == conveyor->tail;
}

bool conveyor_is_full(Conveyor *conveyor) {
    return (conveyor->tail + 1) % conveyor->length == conveyor->head;
}

void conveyor_enqueue(Conveyor *conveyor, Bag *bag) {
    if (conveyor_is_full(conveyor)) {
        printf("Conveyor is full. Bag %d cannot be enqueued.\n", bag->id);
        return;
    }

    conveyor->bags[conveyor->tail] = bag;
    conveyor->tail = (conveyor->tail + 1) % conveyor->length;
}

Bag *conveyor_dequeue(Conveyor *conveyor) {
    if (conveyor_is_empty(conveyor)) {
        printf("Conveyor is empty. No bags to dequeue.\n");
        return NULL;
    }

    Bag *bag = conveyor->bags[conveyor->head];
    conveyor->head = (conveyor->head + 1) % conveyor->length;

    return bag;
}

void conveyor_print(Conveyor *conveyor) {
    printf("Conveyor: ");
    for (int i = conveyor->head; i != conveyor->tail; i = (i + 1) % conveyor->length) {
        printf("%d ", conveyor->bags[i]->id);
    }
    printf("\n");
}

int main() {
    Conveyor conveyor;
    conveyor_init(&conveyor);

    srand(time(NULL));

    // Generate 1000 random bags
    Bag bags[MAX_BAGS];
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i;
        bags[i].destination = "Destination " + rand() % 10;
        bags[i].arrival_time = rand() % 100;
        bags[i].departure_time = rand() % 100;
    }

    // Enqueue the bags onto the conveyor
    for (int i = 0; i < MAX_BAGS; i++) {
        conveyor_enqueue(&conveyor, &bags[i]);
    }

    // Print the conveyor
    conveyor_print(&conveyor);

    // Dequeue the bags from the conveyor
    while (!conveyor_is_empty(&conveyor)) {
        Bag *bag = conveyor_dequeue(&conveyor);
        printf("Bag %d dequeued.\n", bag->id);
    }

    return 0;
}