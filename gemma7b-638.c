//Gemma-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Define the number of passengers
    int num_passengers = 100;

    // Create an array of passenger baggage weights
    int baggage_weights[num_passengers];

    // Generate random baggage weights for each passenger
    for (int i = 0; i < num_passengers; i++)
    {
        baggage_weights[i] = rand() % 50 + 10;
    }

    // Calculate the total weight of baggage
    int total_weight = 0;
    for (int i = 0; i < num_passengers; i++)
    {
        total_weight += baggage_weights[i];
    }

    // Print the total weight of baggage
    printf("Total weight of baggage: %d kg\n", total_weight);

    // Calculate the average baggage weight
    int average_weight = total_weight / num_passengers;

    // Print the average baggage weight
    printf("Average baggage weight: %d kg\n", average_weight);

    // Generate a random number of overweight passengers
    int num_overweight_passengers = rand() % 10;

    // Print the number of overweight passengers
    printf("Number of overweight passengers: %d\n", num_overweight_passengers);

    // Calculate the total overweight baggage weight
    int total_overweight_weight = 0;
    for (int i = 0; i < num_overweight_passengers; i++)
    {
        total_overweight_weight += baggage_weights[i] - 50;
    }

    // Print the total overweight baggage weight
    printf("Total overweight baggage weight: %d kg\n", total_overweight_weight);

    return 0;
}