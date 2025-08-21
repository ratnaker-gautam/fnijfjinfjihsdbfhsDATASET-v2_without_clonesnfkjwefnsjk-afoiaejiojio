//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void clearScreen() {
    printf("\033[H\033[J");
}

void printIntroduction() {
    printf("Welcome to the land of Eldoria!\n");
    printf("You are a brave adventurer seeking to restore balance to the world.\n");
    printf("Your journey begins in the Mystic Forest...\n\n");
}

void printChoices() {
    printf("You can:\n");
    printf("1. Explore the forest\n");
    printf("2. Visit the village\n");
    printf("3. Check your inventory\n");
    printf("4. Exit the game\n");
}

void exploreForest() {
    printf("As you enter the forest, the trees whisper ancient secrets.\n");
    printf("Suddenly, you encounter a magical creature!\n");
    printf("What will you do?\n");
    printf("1. Attempt to communicate\n");
    printf("2. Run away\n");
    printf("3. Attempt to capture it\n");
}

void visitVillage() {
    printf("You arrive at the bustling village of Eldoria.\n");
    printf("The villagers greet you warmly.\n");
    printf("What will you do?\n");
    printf("1. Ask for information\n");
    printf("2. Buy supplies\n");
    printf("3. Help a villager in need\n");
}

void checkInventory() {
    printf("You have the following items:\n");
    printf("- Health Potion\n");
    printf("- Magical Stone\n");
}

void handleForestChoice(int choice) {
    switch (choice) {
        case 1:
            printf("You communicate with the creature, and it grants you wisdom!\n");
            break;
        case 2:
            printf("You run away safely but miss a chance for knowledge!\n");
            break;
        case 3:
            printf("You try to capture it, but it escapes!\n");
            break;
        default:
            printf("Invalid choice!\n");
            break;
    }
}

void handleVillageChoice(int choice) {
    switch (choice) {
        case 1:
            printf("The villagers tell you about a hidden treasure in the forest!\n");
            break;
        case 2:
            printf("You bought a rope and some food for your journey!\n");
            break;
        case 3:
            printf("You help a villager find their lost sheep. They thank you profusely!\n");
            break;
        default:
            printf("Invalid choice!\n");
            break;
    }
}

int main() {
    int choice, forestChoice, villageChoice;
    char command[100];

    clearScreen();
    printIntroduction();

    while (1) {
        printChoices();
        printf("Enter your choice: ");
        fgets(command, sizeof(command), stdin);
        choice = atoi(command);

        switch (choice) {
            case 1:
                exploreForest();
                printf("Choose your action: ");
                fgets(command, sizeof(command), stdin);
                forestChoice = atoi(command);
                handleForestChoice(forestChoice);
                break;

            case 2:
                visitVillage();
                printf("Choose your action: ");
                fgets(command, sizeof(command), stdin);
                villageChoice = atoi(command);
                handleVillageChoice(villageChoice);
                break;

            case 3:
                checkInventory();
                break;

            case 4:
                printf("Thank you for playing! Goodbye!\n");
                exit(0);

            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
        printf("\n");
    }

    return 0;
}