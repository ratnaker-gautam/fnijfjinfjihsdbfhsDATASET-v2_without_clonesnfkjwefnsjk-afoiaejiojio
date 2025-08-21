//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>

// World parameters
#define WORLD_WIDTH 100
#define WORLD_HEIGHT 100

// Baggage parameters
#define NUM_BAGS 100
#define MAX_BAG_WEIGHT 20

// Simulation parameters
#define MAX_STEPS 1000

// Baggage status
typedef enum {
    BAG_CREATED,
    BAG_ON_CONVEYOR,
    BAG_DELIVERED,
    BAG_LOST
} bag_status_t;

// Baggage struct
typedef struct {
    int id;
    int weight;
    bag_status_t status;
} bag_t;

// World struct
typedef struct {
    bag_t bags[NUM_BAGS];
    int num_bags_on_conveyor;
    int num_bags_delivered;
    int num_bags_lost;
} world_t;

// Function prototypes
void init_world(world_t *world);
void update_world(world_t *world);
void draw_world(world_t *world);

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the world
    world_t world;
    init_world(&world);

    // Run the simulation
    for (int step = 0; step < MAX_STEPS; step++) {
        // Update the world
        update_world(&world);

        // Draw the world
        draw_world(&world);
    }

    return 0;
}

void init_world(world_t *world) {
    // Clear the world
    memset(world, 0, sizeof(world_t));

    // Create the bags
    for (int i = 0; i < NUM_BAGS; i++) {
        bag_t *bag = &world->bags[i];
        bag->id = i;
        bag->weight = rand() % MAX_BAG_WEIGHT + 1;
        bag->status = BAG_CREATED;
    }
}

void update_world(world_t *world) {
    // Move the bags on the conveyor
    for (int i = 0; i < world->num_bags_on_conveyor; i++) {
        bag_t *bag = &world->bags[i];
        if (bag->status == BAG_ON_CONVEYOR) {
            // Move the bag forward one space
            i++;

            // Check if the bag has reached the end of the conveyor
            if (i >= world->num_bags_on_conveyor) {
                // Deliver the bag
                bag->status = BAG_DELIVERED;
                world->num_bags_delivered++;
            }
        }
    }

    // Add new bags to the conveyor
    int num_new_bags = rand() % 5;
    for (int i = 0; i < num_new_bags; i++) {
        // Find an empty spot on the conveyor
        int index = -1;
        for (int j = 0; j < NUM_BAGS; j++) {
            if (world->bags[j].status == BAG_CREATED) {
                index = j;
                break;
            }
        }

        // If there is no empty spot, skip adding a new bag
        if (index == -1) {
            break;
        }

        // Add the new bag to the conveyor
        bag_t *bag = &world->bags[index];
        bag->status = BAG_ON_CONVEYOR;
        world->num_bags_on_conveyor++;
    }
}

void draw_world(world_t *world) {
    // Clear the screen
    printf("\033[2J");

    // Draw the conveyor
    printf("+");
    for (int i = 0; i < WORLD_WIDTH - 2; i++) {
        printf("-");
    }
    printf("+\n");

    // Draw the bags
    for (int i = 0; i < NUM_BAGS; i++) {
        bag_t *bag = &world->bags[i];
        switch (bag->status) {
            case BAG_CREATED:
                printf(" ");
                break;
            case BAG_ON_CONVEYOR:
                printf("#");
                break;
            case BAG_DELIVERED:
                printf(".");
                break;
            case BAG_LOST:
                printf("X");
                break;
        }
    }

    // Draw the bottom of the screen
    printf("\n+");
    for (int i = 0; i < WORLD_WIDTH - 2; i++) {
        printf("-");
    }
    printf("+\n");

    // Display the statistics
    printf("Bags delivered: %d\n", world->num_bags_delivered);
    printf("Bags lost: %d\n", world->num_bags_lost);
}