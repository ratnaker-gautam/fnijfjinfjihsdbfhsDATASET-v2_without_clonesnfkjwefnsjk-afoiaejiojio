//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_BAKERS 5
#define NUM_PASTRIES 10

const char *pastry_types[] = {"Croissant", "Eclair", "Brownie", "Danish", "Macaron"};

typedef struct {
    int id;
    int pastries_made;
} baker_t;

void *bake(void *arg) {
    baker_t *baker = (baker_t *)arg;
    
    for (int i = 0; i < NUM_PASTRIES; i++) {
        // Simulate baking time
        int baking_time = rand() % 3 + 1; // random baking time between 1 and 3 seconds
        printf("Baker %d is baking a %s (baking for %d seconds)...\n", 
            baker->id, pastry_types[rand() % (sizeof(pastry_types) / sizeof(char *))], baking_time);
        sleep(baking_time);

        // Update the number of pastries made
        baker->pastries_made++;
        printf("Baker %d has completed baking a pastry! Total pastries: %d\n", 
            baker->id, baker->pastries_made);
    }
    
    printf("Baker %d has finished baking!\n", baker->id);
    return NULL;
}

int main() {
    srand((unsigned int)time(NULL)); // Seed for random number generation
    pthread_t bakers[NUM_BAKERS];
    baker_t baker_data[NUM_BAKERS];

    printf("Welcome to the Bakery!\n");

    // Create threads for each baker
    for (int i = 0; i < NUM_BAKERS; i++) {
        baker_data[i].id = i + 1; // Baker IDs start from 1
        baker_data[i].pastries_made = 0;
        if (pthread_create(&bakers[i], NULL, bake, (void *)&baker_data[i]) != 0) {
            fprintf(stderr, "Error creating thread for baker %d\n", i + 1);
            return EXIT_FAILURE;
        }
    }

    // Wait for all bakers to finish
    for (int i = 0; i < NUM_BAKERS; i++) {
        if (pthread_join(bakers[i], NULL) != 0) {
            fprintf(stderr, "Error joining thread for baker %d\n", i + 1);
            return EXIT_FAILURE;
        }
    }

    printf("All bakers have finished! Time to enjoy the pastries!\n");
    for (int i = 0; i < NUM_BAKERS; i++) {
        printf("Baker %d made %d pastries.\n", baker_data[i].id, baker_data[i].pastries_made);
    }

    return EXIT_SUCCESS;
}