//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIALS 1000000
#define MIN_YEARS 1
#define MAX_YEARS 10000

// Function to generate a random number between min and max
int rand_int(int min, int max)
{
    return rand() % (max - min + 1) + min;
}

// Function to calculate the probability of an alien invasion occurring in a given number of years
double calculate_probability(int years)
{
    double probability = 1.0;
    int i;
    
    for(i = 0; i < years; i++)
    {
        probability *= (1.0 - 0.99);
    }
    
    return probability;
}

int main()
{
    int trials = 0;
    int years = MIN_YEARS;
    int invasions = 0;
    
    srand(time(NULL));
    
    // Main simulation loop
    while(trials < MAX_TRIALS)
    {
        if(rand_int(1, 100) == 1)
        {
            invasions++;
        }
        
        trials++;
    }
    
    printf("In %d years, there is a %.2f%% chance of an alien invasion.\n", years, calculate_probability(years) * 100);
    
    return 0;
}