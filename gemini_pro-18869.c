//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: medieval
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Define the knight's stats
struct knight {
    int strength;
    int agility;
    int endurance;
    int health;
};

// Define the fitness tracker functions
void train(struct knight *knight);
void rest(struct knight *knight);
void displayStats(struct knight *knight);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a new knight
    struct knight knight = {
        .strength = 10,
        .agility = 10,
        .endurance = 10,
        .health = 100
    };

    // Train the knight
    for (int i = 0; i < 10; i++) {
        train(&knight);
    }

    // Rest the knight
    for (int i = 0; i < 5; i++) {
        rest(&knight);
    }

    // Display the knight's stats
    displayStats(&knight);

    return 0;
}

// Train the knight
void train(struct knight *knight) {
    // Increase the knight's strength, agility, and endurance
    knight->strength += 1;
    knight->agility += 1;
    knight->endurance += 1;

    // Decrease the knight's health
    knight->health -= 10;
}

// Rest the knight
void rest(struct knight *knight) {
    // Increase the knight's health
    knight->health += 10;
}

// Display the knight's stats
void displayStats(struct knight *knight) {
    printf("Strength: %d\n", knight->strength);
    printf("Agility: %d\n", knight->agility);
    printf("Endurance: %d\n", knight->endurance);
    printf("Health: %d\n", knight->health);
}