//Gemma-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    // Define a struct to store baggage information
    typedef struct Baggage
    {
        char name[20];
        int weight;
        struct Baggage* next;
    } Baggage;

    // Create a linked list of baggage
    Baggage* head = NULL;

    // Simulate baggage arrival
    for (int i = 0; i < 10; i++)
    {
        // Allocate memory for a new baggage
        Baggage* newBaggage = (Baggage*)malloc(sizeof(Baggage));

        // Get baggage information from the user
        printf("Enter baggage name: ");
        scanf("%s", newBaggage->name);

        printf("Enter baggage weight: ");
        scanf("%d", &newBaggage->weight);

        // Insert the new baggage into the linked list
        if (head == NULL)
        {
            head = newBaggage;
        }
        else
        {
            newBaggage->next = head;
            head = newBaggage;
        }
    }

    // Simulate baggage loading onto the plane
    printf("Loading baggage onto the plane...\n");

    // Traverse the linked list of baggage
    for (Baggage* current = head; current; current = current->next)
    {
        printf("%s (%.2f kg) ", current->name, current->weight);
    }

    // Simulate baggage unloading from the plane
    printf("\nUnloading baggage from the plane...\n");

    // Traverse the linked list of baggage
    for (Baggage* current = head; current; current = current->next)
    {
        printf("%s (%.2f kg) ", current->name, current->weight);
    }

    // Free the memory allocated for baggage
    for (Baggage* current = head; current; current = current->next)
    {
        free(current);
    }

    return 0;
}