//Gemma-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: inquisitive
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

void main()
{
    srand(time(NULL));

    // Create a baggage handling system
    int baggage_count = 0;
    struct baggage_item
    {
        char* name;
        int weight;
        struct baggage_item* next;
    } *baggage_head = NULL;

    // Simulate passengers checking in
    for (int i = 0; i < 100; i++)
    {
        // Generate a random name and weight for the baggage
        char* name = malloc(20);
        sprintf(name, "Passenger %d", i);
        int weight = rand() % 50 + 10;

        // Create a new baggage item
        struct baggage_item* new_item = malloc(sizeof(struct baggage_item));
        new_item->name = name;
        new_item->weight = weight;
        new_item->next = NULL;

        // Add the new item to the baggage list
        if (baggage_head == NULL)
        {
            baggage_head = new_item;
        }
        else
        {
            baggage_head->next = new_item;
            baggage_head = new_item;
        }

        // Increment the baggage count
        baggage_count++;
    }

    // Calculate the total weight of the baggage
    int total_weight = 0;
    for (struct baggage_item* item = baggage_head; item; item = item->next)
    {
        total_weight += item->weight;
    }

    // Print the total weight of the baggage
    printf("Total weight of baggage: %d kg\n", total_weight);

    // Free the baggage items from memory
    for (struct baggage_item* item = baggage_head; item; item = item->next)
    {
        free(item->name);
        free(item);
    }

    return 0;
}