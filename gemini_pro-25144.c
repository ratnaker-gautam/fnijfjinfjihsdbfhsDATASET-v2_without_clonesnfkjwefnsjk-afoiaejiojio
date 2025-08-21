//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CONVEYORS 10

typedef struct bag
{
    int id;
    int weight;
    int destination;
    struct bag *next;
} bag;

typedef struct conveyor
{
    int id;
    bag *head;
    bag *tail;
    int capacity;
    int speed;
} conveyor;

void init_bags(bag *bags)
{
    int i;
    for (i = 0; i < NUM_BAGS; i++)
    {
        bags[i].id = i;
        bags[i].weight = rand() % 50;
        bags[i].destination = rand() % NUM_CONVEYORS;
        bags[i].next = NULL;
    }
}

void init_conveyors(conveyor *conveyors)
{
    int i;
    for (i = 0; i < NUM_CONVEYORS; i++)
    {
        conveyors[i].id = i;
        conveyors[i].head = NULL;
        conveyors[i].tail = NULL;
        conveyors[i].capacity = 100;
        conveyors[i].speed = rand() % 10;
    }
}

void enqueue_bag(conveyor *conveyor, bag *bag)
{
    if (conveyor->head == NULL)
    {
        conveyor->head = bag;
        conveyor->tail = bag;
    }
    else
    {
        conveyor->tail->next = bag;
        conveyor->tail = bag;
    }
}

bag *dequeue_bag(conveyor *conveyor)
{
    bag *bag = conveyor->head;
    if (conveyor->head != NULL)
    {
        conveyor->head = conveyor->head->next;
        if (conveyor->head == NULL)
        {
            conveyor->tail = NULL;
        }
    }
    return bag;
}

void simulate_baggage_handling(bag *bags, conveyor *conveyors)
{
    int i, j;
    for (i = 0; i < NUM_BAGS; i++)
    {
        conveyor *conveyor = &conveyors[bags[i].destination];
        enqueue_bag(conveyor, &bags[i]);
    }

    for (j = 0; j < 100; j++)
    {
        for (i = 0; i < NUM_CONVEYORS; i++)
        {
            conveyor *conveyor = &conveyors[i];
            bag *bag = dequeue_bag(conveyor);
            if (bag != NULL)
            {
                printf("Bag %d (%d kg) delivered to conveyor %d\n", bag->id, bag->weight, i);
            }
        }
    }
}

int main()
{
    srand(time(NULL));

    bag bags[NUM_BAGS];
    conveyor conveyors[NUM_CONVEYORS];

    init_bags(bags);
    init_conveyors(conveyors);
    simulate_baggage_handling(bags, conveyors);

    return 0;
}