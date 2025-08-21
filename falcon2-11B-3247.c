//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to represent a spaceship
typedef struct {
    char name[50];
    int speed;
    int cargoCapacity;
} Spaceship;

// Function to display the spaceship's information
void displaySpaceshipInfo(Spaceship s) {
    printf("Name: %s\n", s.name);
    printf("Speed: %d\n", s.speed);
    printf("Cargo Capacity: %d\n", s.cargoCapacity);
}

// Function to calculate the total cargo weight
float calculateTotalWeight(Spaceship s) {
    float totalWeight = 0.0;
    for (int i = 0; i < s.cargoCapacity; i++) {
        totalWeight += 1.0; // Assuming each item weighs 1 unit
    }
    return totalWeight;
}

// Function to add cargo to the spaceship
void addCargo(Spaceship* s, int item) {
    if (s->cargoCapacity > 0) {
        s->cargoCapacity--;
        printf("Added %d to the cargo\n", item);
    } else {
        printf("Cargo capacity is full\n");
    }
}

// Function to remove cargo from the spaceship
void removeCargo(Spaceship* s, int item) {
    if (s->cargoCapacity > 0) {
        s->cargoCapacity++;
        printf("Removed %d from the cargo\n", item);
    } else {
        printf("Cargo capacity is empty\n");
    }
}

int main() {
    // Create a spaceship
    Spaceship s1 = {"Serenity", 150, 1000};

    // Display the spaceship's information
    displaySpaceshipInfo(s1);

    // Calculate the total cargo weight
    float totalWeight = calculateTotalWeight(s1);
    printf("Total cargo weight: %.2f\n", totalWeight);

    // Add cargo to the spaceship
    addCargo(&s1, 10);
    addCargo(&s1, 20);
    addCargo(&s1, 30);

    // Remove cargo from the spaceship
    removeCargo(&s1, 10);
    removeCargo(&s1, 20);
    removeCargo(&s1, 30);

    // Display the spaceship's information after adding and removing cargo
    displaySpaceshipInfo(s1);

    return 0;
}