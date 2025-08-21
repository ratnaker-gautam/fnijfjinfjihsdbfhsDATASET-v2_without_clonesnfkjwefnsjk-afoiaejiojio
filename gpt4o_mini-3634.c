//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[256];
    int hasAlien;
} Planet;

void printWelcome();
void printPlanets(Planet planets[], int count);
void explorePlanet(Planet planet);
void encounterAlien();
void encounterSpacePirates();
void encounterTreasure();

int main() {
    srand(time(NULL)); // Seed random number generator

    Planet planets[MAX_PLANETS] = {
        {"Zylox", "A desert planet with towering rock formations.", rand() % 2},
        {"Theris", "A lush, forest-covered planet teeming with life.", rand() % 2},
        {"Xylophar", "An icy world filled with hidden caves and ancient ruins.", rand() % 2},
        {"Pyrellia", "A volcanic planet with constant eruptions and fire.", rand() % 2},
        {"Aerilon", "A gaseous planet with floating islands and strange creatures.", rand() % 2}
    };

    printWelcome();
    
    char choice;
    do {
        printPlanets(planets, MAX_PLANETS);
        printf("Choose a planet to explore (1-%d) or 'q' to quit: ", MAX_PLANETS);
        choice = getc(stdin);
        getc(stdin); // Consume newline character
        if (choice >= '1' && choice <= '5') {
            explorePlanet(planets[choice - '1']);
        } else if (choice != 'q') {
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 'q');

    printf("Thank you for playing Space Adventure!\n");
    return 0;
}

void printWelcome() {
    printf("Welcome to Space Adventure!\n");
    printf("Explore mysterious planets and encounter unknown adventures.\n");
    printf("Your journey begins now...\n\n");
}

void printPlanets(Planet planets[], int count) {
    printf("Here are the planets you can explore:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - %s\n", i + 1, planets[i].name, planets[i].description);
    }
}

void explorePlanet(Planet planet) {
    printf("You are exploring: %s\n", planet.name);
    if (planet.hasAlien) {
        encounterAlien();
    } else {
        int encounterType = rand() % 3;
        if (encounterType == 0) {
            encounterSpacePirates();
        } else {
            encounterTreasure();
        }
    }
}

void encounterAlien() {
    printf("You encounter a strange alien! It looks at you curiously.\n");
    printf("Do you want to (1) communicate or (2) run away? ");
    
    char choice;
    choice = getc(stdin);
    getc(stdin); // Consume newline character

    if (choice == '1') {
        printf("You try to communicate with the alien. It seems friendly and gives you a map to hidden treasures!\n");
    } else {
        printf("You decide to run away. The alien looks disappointed.\n");
    }
}

void encounterSpacePirates() {
    printf("Oh no! You have encountered space pirates!\n");
    printf("Do you want to (1) fight them or (2) negotiate? ");
    
    char choice;
    choice = getc(stdin);
    getc(stdin); // Consume newline character

    if (choice == '1') {
        printf("You bravely engage in battle and manage to scare them away!\n");
    } else {
        printf("You negotiate with the pirates and they let you go in exchange for some supplies.\n");
    }
}

void encounterTreasure() {
    printf("You find a hidden treasure chest!\n");
    printf("Do you want to (1) open it or (2) leave it alone? ");
    
    char choice;
    choice = getc(stdin);
    getc(stdin); // Consume newline character

    if (choice == '1') {
        printf("You open the chest and find gold coins and precious gems!\n");
    } else {
        printf("You decide to leave the chest alone, perhaps it’s best not to disturb it.\n");
    }
}