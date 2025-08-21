//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void startJourney();
void exploreForest();
void meetOldMan();
void findTreasure();
void restOnPath();
void displayInstructions();
void pause();

int main() {
    displayInstructions();
    startJourney();
    return 0;
}

void displayInstructions() {
    printf("Welcome to the Serene Forest Adventure.\n");
    printf("You will embark on a journey through a calm and peaceful forest.\n");
    printf("Make choices wisely as you explore your surroundings.\n");
    printf("Press Enter to begin your adventure.\n");
    getchar(); // Wait for the user to press Enter
}

void startJourney() {
    printf("\nAs you step into the forest, the gentle breeze welcomes you.\n");
    printf("Tall trees surround you, casting a calm shadow on the forest floor.\n");
    exploreForest();
}

void exploreForest() {
    char choice[3];
    printf("\nYou can: \n");
    printf("1. Walk deeper into the forest\n");
    printf("2. Sit by a peaceful stream\n");
    printf("3. Follow a path leading to a hill\n");
    
    printf("What do you want to do? (1/2/3): ");
    fgets(choice, sizeof(choice), stdin);
    
    if (strcmp(choice, "1\n") == 0) {
        meetOldMan();
    } else if (strcmp(choice, "2\n") == 0) {
        restOnPath();
    } else if (strcmp(choice, "3\n") == 0) {
        findTreasure();
    } else {
        printf("That's not a valid choice. Let's try again.\n");
        exploreForest();
    }
}

void meetOldMan() {
    printf("\nAs you venture deeper, you encounter an old man sitting under a willow tree.\n");
    printf("He looks wise and serene.\n");
    char choice[3];
    printf("You can:\n");
    printf("1. Ask for guidance\n");
    printf("2. Continue on your path\n");
    
    printf("What will you do? (1/2): ");
    fgets(choice, sizeof(choice), stdin);
    
    if (strcmp(choice, "1\n") == 0) {
        printf("\nThe old man smiles and shares tales of the forest's hidden secrets.\n");
        printf("He tells you about a treasure hidden in a cave nearby.\n");
        findTreasure();
    } else if (strcmp(choice, "2\n") == 0) {
        printf("\nYou smile at the old man and continue on your path, enjoying the peaceful atmosphere.\n");
        exploreForest();
    } else {
        printf("That's not a valid choice. Let's try again.\n");
        meetOldMan();
    }
}

void findTreasure() {
    printf("\nFollowing the old man's directions, you find the cave he spoke of.\n");
    printf("As you carefully enter, a warm light envelops you.\n");
    
    char choice[3];
    printf("Inside the cave, you see:\n");
    printf("1. A chest filled with gold and jewels\n");
    printf("2. A beautiful crystal that sparkles brightly\n");
    
    printf("What do you want to take? (1/2): ");
    fgets(choice, sizeof(choice), stdin);
    
    if (strcmp(choice, "1\n") == 0) {
        printf("\nYou open the chest, and the treasures shine brilliantly!\n");
        printf("This treasure will bring you wealth and happiness for years.\n");
    } else if (strcmp(choice, "2\n") == 0) {
        printf("\nYou take the crystal, and it fills your heart with peace and joy.\n");
        printf("An everlasting reminder of your serene journey.\n");
    } else {
        printf("That's not a valid choice. Let's try again.\n");
        findTreasure();
    }
    
    pause();
}

void restOnPath() {
    printf("\nYou find a soft spot by the stream and settle down for a moment of tranquility.\n");
    printf("The gentle sound of water soothes you, and you feel at peace.\n");
    
    char choice[3];
    printf("You can:\n");
    printf("1. Continue your exploration\n");
    printf("2. Take a nap to rejuvenate yourself\n");
    
    printf("What will you do? (1/2): ");
    fgets(choice, sizeof(choice), stdin);
    
    if (strcmp(choice, "1\n") == 0) {
        exploreForest();
    } else if (strcmp(choice, "2\n") == 0) {
        printf("\nYou close your eyes and drift into a light sleep, recharging your spirit.\n");
        exploreForest();
    } else {
        printf("That's not a valid choice. Let's try again.\n");
        restOnPath();
    }
}

void pause() {
    printf("\nPress Enter to conclude your adventure in the serene forest.\n");
    getchar(); // Wait for the user to press Enter
}