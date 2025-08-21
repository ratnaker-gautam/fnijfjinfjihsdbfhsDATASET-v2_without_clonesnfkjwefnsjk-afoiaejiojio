//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_PLANTS 5

typedef struct {
    int id;
    int growth_stage;
    pthread_t thread;
} Plant;

void* grow_plant(void* arg) {
    Plant* plant = (Plant*)arg;

    for (int i = 0; i < 5; i++) {
        // Simulate growth with sleep
        sleep(1);
        plant->growth_stage++;
        printf("Plant %d: Growing... [Stage %d]\n", plant->id, plant->growth_stage);
    }

    printf("Plant %d: Full grown! 🌼\n", plant->id);
    return NULL;
}

void create_plants(Plant plants[]) {
    for (int i = 0; i < NUM_PLANTS; i++) {
        plants[i].id = i + 1;
        plants[i].growth_stage = 0;
        // Create a new thread for each plant
        if (pthread_create(&plants[i].thread, NULL, grow_plant, &plants[i]) != 0) {
            fprintf(stderr, "Error creating thread for Plant %d\n", plants[i].id);
            exit(1);
        }
    }
}

void wait_for_gardening(Plant plants[]) {
    for (int i = 0; i < NUM_PLANTS; i++) {
        // Wait for each plant to finish growing
        pthread_join(plants[i].thread, NULL);
    }
}

int main() {
    Plant plants[NUM_PLANTS];

    printf("Welcome to the Peaceful Garden 🌳\n");
    printf("Let's plant some flowers...\n");

    create_plants(plants);
    wait_for_gardening(plants);

    printf("All plants have fully grown! 🌻\n");
    printf("Thank you for visiting the Peaceful Garden! 🌈\n");

    return 0;
}