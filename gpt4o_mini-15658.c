//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define NUM_CHEFS 5

// Structure to hold the data for each chef
typedef struct {
    int chef_id;
    char bread_type[20];
    int baking_time; // Time in seconds for baking
} Chef;

// Function that simulates baking bread
void* bake_bread(void* arg) {
    Chef* chef = (Chef*)arg;
    printf("Chef %d started baking %s...\n", chef->chef_id, chef->bread_type);
    sleep(chef->baking_time); // Simulate time taken to bake
    printf("Chef %d finished baking %s!\n", chef->chef_id, chef->bread_type);
    return NULL;
}

int main() {
    pthread_t chefs[NUM_CHEFS];
    Chef chef_data[NUM_CHEFS];

    // Define different breads and their baking times
    char* bread_types[NUM_CHEFS] = {"Sourdough", "Whole Grain", "Baguette", "Focaccia", "Rye"};
    int baking_times[NUM_CHEFS] = {3, 4, 2, 5, 3}; // in seconds

    // Create threads for each chef
    for (int i = 0; i < NUM_CHEFS; i++) {
        chef_data[i].chef_id = i + 1;
        strcpy(chef_data[i].bread_type, bread_types[i]);
        chef_data[i].baking_time = baking_times[i];

        if (pthread_create(&chefs[i], NULL, bake_bread, (void*)&chef_data[i]) != 0) {
            fprintf(stderr, "Error creating chef thread %d\n", i + 1);
            return 1;
        }
    }

    // Wait for all chef threads to finish
    for (int i = 0; i < NUM_CHEFS; i++) {
        pthread_join(chefs[i], NULL);
    }

    printf("All breads are baked and ready to serve!\n");
    return 0;
}