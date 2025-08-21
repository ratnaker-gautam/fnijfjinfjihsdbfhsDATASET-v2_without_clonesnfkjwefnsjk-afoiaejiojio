//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUMBER_OF_STARS 100
#define MAX_NUMBER_OF_MOONS 20

// Define the stars and moons data structures
typedef struct star {
    int x;
    int y;
    int size;
} Star;

typedef struct moon {
    int x;
    int y;
    int size;
} Moon;

// Function to generate random coordinates for stars and moons
void generate_random_coords(Star *stars, int num_stars, Moon *moons, int num_moons) {
    int i, j;
    for (i = 0; i < num_stars; i++) {
        stars[i].x = rand() % (100 - 1) + 1;
        stars[i].y = rand() % (100 - 1) + 1;
        stars[i].size = rand() % (100 - 1) + 1;
    }
    for (j = 0; j < num_moons; j++) {
        moons[j].x = rand() % (100 - 1) + 1;
        moons[j].y = rand() % (100 - 1) + 1;
        moons[j].size = rand() % (100 - 1) + 1;
    }
}

// Function to draw the stars and moons on the screen
void draw_stars_moons(Star *stars, int num_stars, Moon *moons, int num_moons) {
    int i, j;
    for (i = 0; i < num_stars; i++) {
        printf("*%d:%d:%d\n", stars[i].x, stars[i].y, stars[i].size);
    }
    for (j = 0; j < num_moons; j++) {
        printf(" Moon %d:%d:%d\n", moons[j].x, moons[j].y, moons[j].size);
    }
}

int main() {
    // Define the stars and moons data structures
    Star stars[MAX_NUMBER_OF_STARS];
    Moon moons[MAX_NUMBER_OF_MOONS];

    // Generate random coordinates for the stars and moons
    generate_random_coords(stars, MAX_NUMBER_OF_STARS, moons, MAX_NUMBER_OF_MOONS);

    // Draw the stars and moons on the screen
    draw_stars_moons(stars, MAX_NUMBER_OF_STARS, moons, MAX_NUMBER_OF_MOONS);

    return 0;
}