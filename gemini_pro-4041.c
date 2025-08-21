//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Seed the random number generator
void seed_rand() {
    srand(time(NULL));
}

// Generate a random number between min and max
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Generate a random conspiracy theory
void generate_conspiracy() {
    // Topics
    char *topics[] = {"JFK", "9/11", "Moon landing", "Loch Ness Monster", "Bigfoot"};

    // Suspects
    char *suspects[] = {"CIA", "FBI", "Illuminati", "New World Order", "Reptilians"};

    // Plots
    char *plots[] = {"control the world", "hide the truth", "manipulate the masses", "enslave humanity", "start a war"};

    // Motives
    char *motives[] = {"power", "money", "control", "vengeance", "greed"};

    // Select a random topic, suspect, plot, and motive
    int topic = rand_range(0, 4);
    int suspect = rand_range(0, 4);
    int plot = rand_range(0, 4);
    int motive = rand_range(0, 4);

    // Generate the conspiracy theory
    printf("The %s was a hoax orchestrated by the %s to %s the world for %s.\n", topics[topic], suspects[suspect], plots[plot], motives[motive]);
}

// Main function
int main() {
    // Seed the random number generator
    seed_rand();

    // Generate 10 conspiracy theories
    for (int i = 0; i < 10; i++) {
        generate_conspiracy();
    }

    return 0;
}