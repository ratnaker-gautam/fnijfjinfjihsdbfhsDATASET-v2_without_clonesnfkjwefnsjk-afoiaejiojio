//Gemma-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Define baggage handling structure
    struct baggage
    {
        char name[20];
        int weight;
        struct baggage* next;
    };

    // Create a baggage list
    struct baggage* head = NULL;

    // Simulate baggage check-in
    void check_in(char* name, int weight)
    {
        // Allocate memory for new baggage
        struct baggage* new_baggage = malloc(sizeof(struct baggage));

        // Copy baggage information
        strcpy(new_baggage->name, name);
        new_baggage->weight = weight;

        // Insert baggage into list
        if (head == NULL)
        {
            head = new_baggage;
        }
        else
        {
            new_baggage->next = head;
            head = new_baggage;
        }
    }

    // Simulate baggage claim
    void claim(char* name)
    {
        // Search for baggage
        struct baggage* current_baggage = head;
        while (current_baggage)
        {
            if (strcmp(current_baggage->name, name) == 0)
            {
                // Found baggage, remove from list
                struct baggage* previous_baggage = NULL;
                while (previous_baggage)
                {
                    if (previous_baggage->next == current_baggage)
                    {
                        previous_baggage->next = current_baggage->next;
                        free(current_baggage);
                        return;
                    }
                    previous_baggage = current_baggage;
                }
                // Baggage not found
                printf("Error: Baggage not found.\n");
            }
            current_baggage = current_baggage->next;
        }
    }

    // Test code
    check_in("John Doe", 20);
    check_in("Jane Doe", 15);
    claim("John Doe");
    claim("Jane Doe");

    return 0;
}