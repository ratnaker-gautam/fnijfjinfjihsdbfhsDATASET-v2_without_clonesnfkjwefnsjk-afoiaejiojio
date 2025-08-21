//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a structure to represent a baggage item
typedef struct {
    int size;
    int weight;
} Baggage;

// Define a function to generate a random size and weight for a baggage item
void generate_baggage(Baggage* baggage) {
    srand(time(NULL));
    int size = rand() % 10 + 1;
    int weight = rand() % 10 + 1;
    baggage->size = size;
    baggage->weight = weight;
}

// Define a function to sort the baggage items by size
void sort_baggage(Baggage* baggage, int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (baggage[j].size > baggage[j+1].size) {
                Baggage temp = baggage[j];
                baggage[j] = baggage[j+1];
                baggage[j+1] = temp;
            }
        }
    }
}

// Define a function to print the sorted list of baggage items
void print_baggage(Baggage* baggage, int n) {
    for (int i = 0; i < n; i++) {
        printf("Size: %d, Weight: %d\n", baggage[i].size, baggage[i].weight);
    }
}

int main() {
    // Create an array to hold the baggage items
    Baggage baggage[100];
    
    // Generate 100 random baggage items
    for (int i = 0; i < 100; i++) {
        generate_baggage(&baggage[i]);
    }
    
    // Sort the baggage items by size
    sort_baggage(baggage, 100);
    
    // Print the sorted list of baggage items
    print_baggage(baggage, 100);
    
    return 0;
}