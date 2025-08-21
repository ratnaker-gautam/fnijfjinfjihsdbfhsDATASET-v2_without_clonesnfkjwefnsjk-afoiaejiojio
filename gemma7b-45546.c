//Gemma-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define MAX_BAG_NUMBER 20
#define MAX_BAG_WEIGHT 50

typedef struct Bag
{
    int number;
    char *name;
    int weight;
} Bag;

Bag bags[MAX_BAG_NUMBER];

void initializeBags()
{
    for (int i = 0; i < MAX_BAG_NUMBER; i++)
    {
        bags[i].number = -1;
        bags[i].name = NULL;
        bags[i].weight = 0;
    }
}

void addBag(char *name, int weight)
{
    for (int i = 0; i < MAX_BAG_NUMBER; i++)
    {
        if (bags[i].number == -1)
        {
            bags[i].number = i;
            bags[i].name = name;
            bags[i].weight = weight;
            return;
        }
    }

    printf("Error: Bag limit exceeded.\n");
}

void calculateTotalWeight()
{
    int totalWeight = 0;
    for (int i = 0; i < MAX_BAG_NUMBER; i++)
    {
        if (bags[i].number != -1)
        {
            totalWeight += bags[i].weight;
        }
    }

    printf("Total weight: %d kg\n", totalWeight);
}

int main()
{
    initializeBags();

    addBag("John's Bag", 20);
    addBag("Mary's Bag", 30);
    addBag("Peter's Bag", 10);

    calculateTotalWeight();

    return 0;
}