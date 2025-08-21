//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_SECTORS 100
#define SECTOR_SIZE 1000

// Data structures
typedef struct sector {
    int x, y;
    int num_stars;
    int num_planets;
    int num_moons;
} sector;

// Global variables
sector sectors[NUM_SECTORS];

// Function prototypes
void generate_sector(sector *sector);
void *generate_sectors(void *arg);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_sectors, NULL);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the generated sectors
    for (int i = 0; i < NUM_SECTORS; i++) {
        printf("Sector %d: (%d, %d) - %d stars, %d planets, %d moons\n", i, sectors[i].x, sectors[i].y, sectors[i].num_stars, sectors[i].num_planets, sectors[i].num_moons);
    }

    return 0;
}

// Function to generate a sector
void generate_sector(sector *sector) {
    // Set the sector's coordinates
    sector->x = rand() % SECTOR_SIZE;
    sector->y = rand() % SECTOR_SIZE;

    // Generate the number of stars, planets, and moons in the sector
    sector->num_stars = rand() % 100;
    sector->num_planets = rand() % 10;
    sector->num_moons = rand() % 5;
}

// Function to generate sectors
void *generate_sectors(void *arg) {
    // Generate the sectors
    for (int i = 0; i < NUM_SECTORS / NUM_THREADS; i++) {
        generate_sector(&sectors[i]);
    }

    return NULL;
}