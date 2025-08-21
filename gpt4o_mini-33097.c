//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLANETS 10
#define MAX_DESCRIPTION_LENGTH 256

typedef struct {
    char name[50];
    char description[MAX_DESCRIPTION_LENGTH];
    int distance; // in light years
    int hasLife; // 1 if there is life, 0 otherwise
} Planet;

void initializePlanets(Planet planets[], int *planetCount) {
    *planetCount = 0;

    strcpy(planets[*planetCount].name, "Aqua");
    strcpy(planets[*planetCount].description, 
           "A tranquil planet covered in oceans and gentle waves. Home to peaceful sea creatures.");
    planets[*planetCount].distance = 5;
    planets[*planetCount].hasLife = 1;
    (*planetCount)++;

    strcpy(planets[*planetCount].name, "Verdant");
    strcpy(planets[*planetCount].description, 
           "A lush planet filled with green forests and soft meadows. Known for its gentle flora.");
    planets[*planetCount].distance = 10;
    planets[*planetCount].hasLife = 1;
    (*planetCount)++;

    strcpy(planets[*planetCount].name, "Solara");
    strcpy(planets[*planetCount].description, 
           "A warm planet bathed in sunlight and colorful flowers. The delight of sunbathers lies here.");
    planets[*planetCount].distance = 15;
    planets[*planetCount].hasLife = 1;
    (*planetCount)++;

    strcpy(planets[*planetCount].name, "Cyrano");
    strcpy(planets[*planetCount].description, 
           "A rocky but serene planet where winds hum a melodious tune. Home to gentle giants.");
    planets[*planetCount].distance = 20;
    planets[*planetCount].hasLife = 0;
    (*planetCount)++;

    // Additional planets can be added similarly.
}

void displayPlanets(const Planet planets[], int planetCount) {
    printf("Welcome to the Tranquil Space Adventure!\n\n");
    printf("Here are the planets you can explore:\n\n");

    for (int i = 0; i < planetCount; i++) {
        printf("%d. %s\n", i + 1, planets[i].name);
        printf("   Description: %s\n", planets[i].description);
        printf("   Distance: %d light years\n", planets[i].distance);
        printf("   Habitable: %s\n\n", (planets[i].hasLife ? "Yes" : "No"));
    }
}

void explorePlanet(const Planet *planet) {
    printf("You have chosen to explore %s!\n", planet->name);
    printf("Description: %s\n", planet->description);
    
    if (planet->hasLife) {
        printf("As you step onto its surface, you feel the warm embrace of nature.\n");
        printf("You encounter friendly creatures that communicate through gentle sounds.\n");
    } else {
        printf("The landscape is quiet and serene, with mountains and rivers.\n");
        printf("You enjoy the calmness and beauty of the scenery, perfect for reflection.\n");
    }

    printf("You take a moment to appreciate the beauty of the universe around you.\n\n");
}

int main() {
    Planet planets[MAX_PLANETS];
    int planetCount;

    initializePlanets(planets, &planetCount);
    displayPlanets(planets, planetCount);

    int choice;
    printf("Which planet would you like to explore? (Enter a number 1-%d): ", planetCount);
    scanf("%d", &choice);

    if (choice < 1 || choice > planetCount) {
        printf("Invalid choice. Please run the program again to explore the planets.\n");
        return 1;
    }

    explorePlanet(&planets[choice - 1]);

    printf("Thank you for joining this peaceful space adventure!\n");
    return 0;
}