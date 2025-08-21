//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 100

typedef struct {
    char name[MAX_BUFFER];
    char description[MAX_BUFFER];
    void (*action)(void);
} Location;

void startAdventure();
void exploreForest();
void meetWizard();
void findTreasure();
void strangeEncounter();
void chooseAgain();
void invalidChoice();

Location locations[3];

void initLocations() {
    strcpy(locations[0].name, "The Forest Entrance");
    strcpy(locations[0].description, "You stand before a dark and twisted forest. Will you enter?");
    locations[0].action = exploreForest;

    strcpy(locations[1].name, "The Wizard's Glade");
    strcpy(locations[1].description, "You encounter a wise old wizard. What will you ask him?");
    locations[1].action = meetWizard;

    strcpy(locations[2].name, "Hidden Treasure Cave");
    strcpy(locations[2].description, "You find a secret passage leading to a cave filled with gold! Will you take the gold?");
    locations[2].action = findTreasure;
}

void startAdventure() {
    printf("Welcome to the Magical Forest Adventure!\n");
    printf("Your journey begins at the %s\n", locations[0].name);
    printf("%s\n", locations[0].description);
    locations[0].action();
}

void exploreForest() {
    char choice[MAX_BUFFER];
    printf("\nDo you want to 'enter' the forest or 'leave'? ");
    fgets(choice, MAX_BUFFER, stdin);
    choice[strcspn(choice, "\n")] = 0; // Remove newline

    if (strcmp(choice, "enter") == 0) {
        printf("\nYou bravely enter the forest...\n");
        printf("%s\n", locations[1].description);
        locations[1].action();
    } else {
        printf("\nYou chose to exit the adventure. Goodbye!\n");
        exit(0);
    }
}

void meetWizard() {
    char choice[MAX_BUFFER];
    printf("\nDo you want to ask about 'magic' or 'treasure'? ");
    fgets(choice, MAX_BUFFER, stdin);
    choice[strcspn(choice, "\n")] = 0; // Remove newline

    if (strcmp(choice, "magic") == 0) {
        printf("\nThe wizard teaches you a powerful spell!\n");
        chooseAgain();
    } else if (strcmp(choice, "treasure") == 0) {
        printf("\nThe wizard gives you a map leading to a treasure!\n");
        locations[2].action();
    } else {
        invalidChoice();
        meetWizard();
    }
}

void findTreasure() {
    char choice[MAX_BUFFER];
    printf("\nDo you want to 'take' the treasure or 'leave' it? ");
    fgets(choice, MAX_BUFFER, stdin);
    choice[strcspn(choice, "\n")] = 0; // Remove newline

    if (strcmp(choice, "take") == 0) {
        printf("\nYou have filled your pockets with gleaming gold!\nYou are now rich!\n");
    } else {
        printf("\nYou leave the treasure behind, valuing peace over wealth. A wise choice!\n");
    }
    chooseAgain();
}

void strangeEncounter() {
    printf("\nYou encounter a strange creature!\n");
    printf("What will you do? Run away or try to talk?\n");
}

void chooseAgain() {
    char choice[MAX_BUFFER];
    printf("\nDo you want to 'continue' your adventure or 'quit'? ");
    fgets(choice, MAX_BUFFER, stdin);
    choice[strcspn(choice, "\n")] = 0; // Remove newline

    if (strcmp(choice, "continue") == 0) {
        exploreForest();
    } else {
        printf("\nThank you for playing! Goodbye!\n");
        exit(0);
    }
}

void invalidChoice() {
    printf("\nThat is not a valid choice. Please try again.\n");
}

int main() {
    initLocations();
    startAdventure();
    return 0;
}