//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Planet {
    char name[50];
    int resources;
    int danger;
};

void initPlanets(struct Planet planets[]) {
    int i;
    for (i = 0; i < 10; i++) {
        planets[i].resources = rand() % 100;
        planets[i].danger = rand() % 10;
        sprintf(planets[i].name, "Planet %d", i + 1);
    }
}

void printPlanetInfo(struct Planet planet) {
    printf("Name: %s\n", planet.name);
    printf("Resources: %d\n", planet.resources);
    printf("Danger Level: %d\n", planet.danger);
}

int main() {
    struct Planet planets[10];
    initPlanets(planets);

    int choice;
    do {
        system("clear");
        printf("Space Adventure\n");
        printf("1. Explore a planet\n");
        printf("2. View planet info\n");
        printf("3. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Explore a planet
                int index;
                do {
                    printf("Enter the index of the planet you want to explore (1-10): ");
                    scanf("%d", &index);
                } while (index < 1 || index > 10);

                int resourcesGained = planets[index - 1].resources * rand() % 100;
                int dangerLevel = planets[index - 1].danger + rand() % 5;

                printf("You explored Planet %s.\n", planets[index - 1].name);
                if (dangerLevel > 0) {
                    printf("You encountered some danger and lost %d resources.\n", dangerLevel);
                    resourcesGained -= dangerLevel;
                }
                printf("You gained %d resources.\n", resourcesGained);
                break;

            case 2:
                // View planet info
                int planetIndex;
                do {
                    printf("Enter the index of the planet you want to view info for (1-10): ");
                    scanf("%d", &planetIndex);
                } while (planetIndex < 1 || planetIndex > 10);

                printPlanetInfo(planets[planetIndex - 1]);
                break;

            case 3:
                printf("Thanks for playing!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}