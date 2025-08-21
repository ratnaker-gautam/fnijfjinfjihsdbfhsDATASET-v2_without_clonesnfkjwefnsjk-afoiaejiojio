//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of stars in the galaxy
#define NUM_STARS 1000

// Define the maximum speed of a star
#define MAX_SPEED 10

// Define the maximum distance between two stars
#define MAX_DISTANCE 100

// Define the size of the galaxy
#define GALAXY_SIZE 1000

// Create a struct to represent a star
typedef struct {
    float x;
    float y;
    float z;
    float speed;
} star;

// Create an array of stars
star stars[NUM_STARS];

// Initialize the galaxy
void init_galaxy() {
    // Set the random seed
    srand(time(NULL));

    // Initialize the stars
    for (int i = 0; i < NUM_STARS; i++) {
        // Set the position of the star
        stars[i].x = rand() % GALAXY_SIZE;
        stars[i].y = rand() % GALAXY_SIZE;
        stars[i].z = rand() % GALAXY_SIZE;

        // Set the speed of the star
        stars[i].speed = rand() % MAX_SPEED;
    }
}

// Update the galaxy
void update_galaxy() {
    // Update the position of each star
    for (int i = 0; i < NUM_STARS; i++) {
        // Get the current position of the star
        float x = stars[i].x;
        float y = stars[i].y;
        float z = stars[i].z;

        // Get the speed of the star
        float speed = stars[i].speed;

        // Calculate the new position of the star
        float new_x = x + speed;
        float new_y = y + speed;
        float new_z = z + speed;

        // Wrap the star around the galaxy if it goes out of bounds
        if (new_x > GALAXY_SIZE) {
            new_x = 0;
        } else if (new_x < 0) {
            new_x = GALAXY_SIZE;
        }

        if (new_y > GALAXY_SIZE) {
            new_y = 0;
        } else if (new_y < 0) {
            new_y = GALAXY_SIZE;
        }

        if (new_z > GALAXY_SIZE) {
            new_z = 0;
        } else if (new_z < 0) {
            new_z = GALAXY_SIZE;
        }

        // Set the new position of the star
        stars[i].x = new_x;
        stars[i].y = new_y;
        stars[i].z = new_z;
    }
}

// Draw the galaxy
void draw_galaxy() {
    // Clear the screen
    system("clear");

    // Draw the stars
    for (int i = 0; i < NUM_STARS; i++) {
        // Get the position of the star
        float x = stars[i].x;
        float y = stars[i].y;
        float z = stars[i].z;

        // Draw the star
        printf("*");
    }
}

// Main function
int main() {
    // Initialize the galaxy
    init_galaxy();

    // Update the galaxy
    update_galaxy();

    // Draw the galaxy
    draw_galaxy();

    return 0;
}