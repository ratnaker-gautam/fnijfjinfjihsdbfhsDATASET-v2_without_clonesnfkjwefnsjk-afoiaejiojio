//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define GRATITUDE_MAX 100
#define GRATITUDE_MIN 1

// Define a struct to hold our gratitude data
struct gratitude {
    int amount; // amount of gratitude
    int frequency; // frequency of gratitude
};

// Function to calculate the total gratitude
int total_gratitude(struct gratitude *gratitude) {
    return gratitude->amount * gratitude->frequency;
}

// Function to calculate the average gratitude
float average_gratitude(struct gratitude *gratitude) {
    return (float)total_gratitude(gratitude) / GRATITUDE_MAX;
}

// Function to generate a random gratitude amount
int random_gratitude(struct gratitude *gratitude) {
    return rand() % GRATITUDE_MAX + GRATITUDE_MIN;
}

// Function to print the gratitude data
void print_gratitude(struct gratitude *gratitude) {
    printf("Gratitude: %d x %d = %d\n", gratitude->amount, gratitude->frequency, total_gratitude(gratitude));
}

int main() {
    // Initialize our gratitude struct
    struct gratitude gratitude = {10, 5};

    // Generate 100 random gratitude amounts
    for (int i = 0; i < 100; i++) {
        gratitude.amount = random_gratitude(&gratitude);
        gratitude.frequency++;
    }

    // Calculate the total and average gratitude
    int total = total_gratitude(&gratitude);
    float average = average_gratitude(&gratitude);

    // Print the gratitude data
    print_gratitude(&gratitude);

    // Calculate the maximum gratitude
    int max = GRATITUDE_MAX;

    // Check if the average gratitude is greater than the maximum
    if (average > max) {
        max = average;
    }

    // Print the maximum gratitude
    printf("Maximum Gratitude: %d\n", max);

    return 0;
}