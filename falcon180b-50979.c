//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_BAGS 1000
#define NUM_DESTINATIONS 10
#define BAG_SIZE 50

typedef struct {
    int destination;
    int size;
} Bag;

Bag bags[NUM_BAGS];
int num_bags = 0;

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].size = rand() % BAG_SIZE + 1;
        num_bags++;
    }

    printf("Welcome to the Airport Baggage Handling Simulation!\n");
    printf("There are %d bags to be sorted.\n", num_bags);

    int max_attempts = 10;
    int attempts = 0;

    while (num_bags > 0 && attempts < max_attempts) {
        attempts++;

        int success_count = 0;

        for (int i = 0; i < num_bags; i++) {
            int destination = bags[i].destination;
            int size = bags[i].size;

            if (size <= 50) {
                printf("Bag %d (size %d) is small enough for destination %d.\n", i + 1, size, destination);
                success_count++;
            } else {
                printf("Bag %d (size %d) is too large for destination %d.\n", i + 1, size, destination);
            }
        }

        if (success_count == num_bags) {
            printf("All bags have been successfully sorted!\n");
            break;
        } else {
            printf("Attempt %d failed. Retrying...\n", attempts);
        }
    }

    if (attempts >= max_attempts) {
        printf("Sorry, we were unable to sort all the bags within the maximum number of attempts.\n");
    }

    return 0;
}