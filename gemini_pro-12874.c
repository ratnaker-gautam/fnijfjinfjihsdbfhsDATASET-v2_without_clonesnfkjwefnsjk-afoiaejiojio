//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_CONVEYORS 10

typedef struct {
    int id;
    int weight;
    int destination;
} Baggage;

typedef struct {
    int id;
    int start;
    int end;
    int speed;
    bool occupied;
} Conveyor;

typedef struct {
    int num_bags;
    Baggage bags[MAX_BAGS];
} Queue;

void init_baggage(Baggage *baggage, int id, int weight, int destination) {
    baggage->id = id;
    baggage->weight = weight;
    baggage->destination = destination;
}

void init_conveyor(Conveyor *conveyor, int id, int start, int end, int speed) {
    conveyor->id = id;
    conveyor->start = start;
    conveyor->end = end;
    conveyor->speed = speed;
    conveyor->occupied = false;
}

void init_queue(Queue *queue) {
    queue->num_bags = 0;
}

bool is_empty(Queue *queue) {
    return queue->num_bags == 0;
}

bool is_full(Queue *queue) {
    return queue->num_bags == MAX_BAGS;
}

void enqueue(Queue *queue, Baggage baggage) {
    if (!is_full(queue)) {
        queue->bags[queue->num_bags++] = baggage;
    }
}

Baggage dequeue(Queue *queue) {
    if (!is_empty(queue)) {
        return queue->bags[--queue->num_bags];
    }
}

void move_baggage(Conveyor *conveyor, Baggage *baggage) {
    if (!conveyor->occupied) {
        conveyor->occupied = true;
        baggage->destination = conveyor->end;
    }
}

void update_conveyors(Conveyor *conveyors, int num_conveyors, int time) {
    for (int i = 0; i < num_conveyors; i++) {
        if (conveyors[i].occupied) {
            conveyors[i].start += conveyors[i].speed * time;
            if (conveyors[i].start >= conveyors[i].end) {
                conveyors[i].occupied = false;
            }
        }
    }
}

void print_baggage(Baggage baggage) {
    printf("Baggage %d: weight = %d, destination = %d\n", baggage.id, baggage.weight, baggage.destination);
}

void print_conveyors(Conveyor *conveyors, int num_conveyors) {
    for (int i = 0; i < num_conveyors; i++) {
        printf("Conveyor %d: start = %d, end = %d, speed = %d, occupied = %d\n", conveyors[i].id, conveyors[i].start, conveyors[i].end, conveyors[i].speed, conveyors[i].occupied);
    }
}

int main() {
    srand(time(NULL));

    int num_bags = rand() % MAX_BAGS + 1;
    Baggage baggage[num_bags];
    for (int i = 0; i < num_bags; i++) {
        init_baggage(&baggage[i], i, rand() % 50 + 1, rand() % 10 + 1);
    }

    int num_conveyors = rand() % MAX_CONVEYORS + 1;
    Conveyor conveyors[num_conveyors];
    for (int i = 0; i < num_conveyors; i++) {
        init_conveyor(&conveyors[i], i, rand() % 100, rand() % 1000, rand() % 10 + 1);
    }

    Queue queue;
    init_queue(&queue);

    for (int i = 0; i < num_bags; i++) {
        enqueue(&queue, baggage[i]);
    }

    int time = 0;
    while (!is_empty(&queue)) {
        update_conveyors(conveyors, num_conveyors, time);

        for (int i = 0; i < num_conveyors; i++) {
            if (!conveyors[i].occupied) {
                Baggage baggage = dequeue(&queue);
                move_baggage(&conveyors[i], &baggage);
            }
        }

        time++;
    }

    print_conveyors(conveyors, num_conveyors);

    return 0;
}