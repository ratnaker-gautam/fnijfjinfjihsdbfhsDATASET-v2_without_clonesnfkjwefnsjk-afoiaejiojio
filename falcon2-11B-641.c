//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of bags and time intervals
#define NUM_BAGS 100
#define TIME_INTERVAL 10

int main() {
    // Create an array of bag IDs
    int bag_ids[NUM_BAGS];

    // Initialize the bag IDs randomly
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bag_ids[i] = rand() % 10000;
    }

    // Sort the bag IDs in ascending order
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = 0; j < NUM_BAGS - i - 1; j++) {
            if (bag_ids[j] > bag_ids[j + 1]) {
                int temp = bag_ids[j];
                bag_ids[j] = bag_ids[j + 1];
                bag_ids[j + 1] = temp;
            }
        }
    }

    // Print the sorted bag IDs
    printf("Sorted Bag IDs: ");
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("%d ", bag_ids[i]);
    }
    printf("\n");

    // Simulate baggage handling
    for (int i = 0; i < NUM_BAGS; i++) {
        // Simulate random time intervals for each bag
        for (int j = 0; j < TIME_INTERVAL; j++) {
            printf("Bag %d is being handled at time %d...\n", bag_ids[i], j + 1);
        }
    }

    // Print the final sorted bag IDs
    printf("Final Sorted Bag IDs: ");
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("%d ", bag_ids[i]);
    }
    printf("\n");

    return 0;
}