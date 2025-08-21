//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of stars in the galaxy
#define MAX_STARS 1000

// Define the structure of a star
typedef struct Star {
    int x;
    int y;
    int z;
    int brightness;
} Star;

// Function to generate a random star
Star generate_star() {
    Star star;
    star.x = rand() % MAX_STARS;
    star.y = rand() % MAX_STARS;
    star.z = rand() % MAX_STARS;
    star.brightness = rand() % 10;
    return star;
}

// Function to print a star
void print_star(Star star) {
    printf("(");
    printf("%d, %d, %d), ", star.x, star.y, star.z);
    printf("brightness: %d)\n", star.brightness);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of stars
    Star stars[MAX_STARS];

    // Generate the stars
    for (int i = 0; i < MAX_STARS; i++) {
        stars[i] = generate_star();
    }

    // Print the stars
    for (int i = 0; i < MAX_STARS; i++) {
        print_star(stars[i]);
    }

    return 0;
}