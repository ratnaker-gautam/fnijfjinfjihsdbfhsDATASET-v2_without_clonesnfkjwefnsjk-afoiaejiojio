//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Define some constants
#define MAX_PLANETS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int distanceFromEarth; // distance in light years
    char description[100];
} Planet;

Planet planets[MAX_PLANETS];
int planetCount = 0;

// Function Prototypes
void initializePlanets();
void displayPlanets();
void explorePlanet(int index);
void travelToPlanet(int index);

int main() {
    int choice;
    
    initializePlanets();
    
    printf("Welcome to the Peaceful Space Adventure!\n");
    printf("You are the captain of the starship 'Serenity'.\n\n");
    
    while (1) {
        printf("Choose an option:\n");
        printf("1. Display Planets\n");
        printf("2. Explore a Planet\n");
        printf("3. Take a Rest\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayPlanets();
                break;
            case 2: {
                int planetIndex;
                printf("Enter the planet number to explore (1 to %d): ", planetCount);
                scanf("%d", &planetIndex);
                if (planetIndex < 1 || planetIndex > planetCount) {
                    printf("Invalid planet number!\n");
                } else {
                    explorePlanet(planetIndex - 1);
                }
                break;
            }
            case 3:
                printf("Taking a rest aboard the ship... Enjoy the peacefulness of space.\n\n");
                sleep(2); // Simulate a short rest
                break;
            case 4:
                printf("Thank you for embarking on this journey! Safe travels!\n");
                exit(0);
            default:
                printf("Invalid choice! Please choose again.\n");
        }
    }

    return 0;
}

void initializePlanets() {
    strcpy(planets[0].name, "Elysium");
    planets[0].distanceFromEarth = 10;
    strcpy(planets[0].description, "A serene planet known for its vast fields of flowers.");

    strcpy(planets[1].name, "Harmonia");
    planets[1].distanceFromEarth = 15;
    strcpy(planets[1].description, "A peaceful world covered in lush greenery and gentle rivers.");

    strcpy(planets[2].name, "Tranquil");
    planets[2].distanceFromEarth = 20;
    strcpy(planets[2].description, "Home to gentle breezes and soft music produced by nature.");

    strcpy(planets[3].name, "Serenity");
    planets[3].distanceFromEarth = 25;
    strcpy(planets[3].description, "A planet with soothing oceans and calm beaches.");

    strcpy(planets[4].name, "Zenith");
    planets[4].distanceFromEarth = 30;
    strcpy(planets[4].description, "A mountain planet offering breathtaking views and quietude.");
    
    planetCount = 5;
}

void displayPlanets() {
    printf("\nAvailable Planets:\n");
    for (int i = 0; i < planetCount; i++) {
        printf("%d. %s (Distance: %d light years)\n", i + 1, planets[i].name, planets[i].distanceFromEarth);
    }
    printf("\n");
}

void explorePlanet(int index) {
    printf("\nExploring %s...\n", planets[index].name);
    printf("Description: %s\n", planets[index].description);
    travelToPlanet(index);
}

void travelToPlanet(int index) {
    printf("Traveling to %s...\n", planets[index].name);
    sleep(3); // Simulating travel time
    printf("You have arrived at %s. Enjoy your visit!\n\n", planets[index].name);
}