//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CHARACTERS 10
#define MAX_SCENES 5

typedef struct {
    char name[50];
    int year;
    char role[50];
} Character;

typedef struct {
    char description[200];
} Scene;

Character characters[MAX_CHARACTERS];
Scene scenes[MAX_SCENES];

void initializeCharacters() {
    strcpy(characters[0].name, "Romeo Montague");
    characters[0].year = 1595;
    strcpy(characters[0].role, "Lover");

    strcpy(characters[1].name, "Juliet Capulet");
    characters[1].year = 1595;
    strcpy(characters[1].role, "Lover");

    strcpy(characters[2].name, "Mercutio");
    characters[2].year = 1595;
    strcpy(characters[2].role, "Friend");

    strcpy(characters[3].name, "Tybalt");
    characters[3].year = 1595;
    strcpy(characters[3].role, "Antagonist");

    strcpy(characters[4].name, "Friar Laurence");
    characters[4].year = 1595;
    strcpy(characters[4].role, "Mentor");

    strcpy(characters[5].name, "Nurse");
    characters[5].year = 1595;
    strcpy(characters[5].role, "Caregiver");

    // Add other characters if needed
}

void initializeScenes() {
    strcpy(scenes[0].description, "The balcony scene where love blooms.");
    strcpy(scenes[1].description, "The fateful duel between Tybalt and Mercutio.");
    strcpy(scenes[2].description, "The secret marriage in Friar Laurence's cell.");
    strcpy(scenes[3].description, "The tragedy of Romeo and Juliet's final moments.");
    strcpy(scenes[4].description, "The feud between the Montagues and Capulets.");
}

void displayCharacters() {
    printf("Character list:\n");
    for (int i = 0; i < MAX_CHARACTERS; i++) {
        if (strlen(characters[i].name) > 0) {
            printf("Name: %s, Year: %d, Role: %s\n", characters[i].name, characters[i].year, characters[i].role);
        }
    }
}

void displayScenes() {
    printf("\nScenes:\n");
    for (int i = 0; i < MAX_SCENES; i++) {
        printf("Scene %d: %s\n", i + 1, scenes[i].description);
    }
}

void timeTravel(int sceneIndex) {
    if(sceneIndex < 0 || sceneIndex >= MAX_SCENES) {
        printf("Invalid scene index. Choose a valid scene.\n");
        return;
    }
    printf("\nYou have traveled to the year %d.\n", characters[0].year);
    printf("You arrive at the scene: %s\n", scenes[sceneIndex].description);
    printf("Characters present:\n");
    displayCharacters();
    printf("The atmosphere is thick with love and tragedy.\n\n");
}

int main() {
    int choice;

    initializeCharacters();
    initializeScenes();

    while (1) {
        printf("Welcome to the Romeo and Juliet Time Travel Simulator!\n");
        printf("1. View Characters\n");
        printf("2. View Scenes\n");
        printf("3. Time Travel to a Scene\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayCharacters();
                break;
            case 2:
                displayScenes();
                break;
            case 3: {
                int sceneIndex;
                printf("Enter the scene number you wish to visit (1 to %d): ", MAX_SCENES);
                scanf("%d", &sceneIndex);
                timeTravel(sceneIndex - 1);
                break;
            }
            case 4:
                printf("Thank you for visiting the world of Romeo and Juliet. Farewell!\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
    }

    return 0;
}