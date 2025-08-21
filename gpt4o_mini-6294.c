//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printWelcome() {
    printf("====================================\n");
    printf("  WELCOME TO MYSTIC FOREST ADVENTURE!  \n");
    printf("====================================\n");
    printf("In this game, you are an adventurer\n");
    printf("navigating through a magical forest. \n");
    printf("Make wise choices to find treasures or face challenges!\n");
    printf("====================================\n");
}

void forestPathChoices() {
    printf("\nYou enter the Mystic Forest...\n");
    
    printf("You see two paths before you:\n");
    printf("1. The left path, which is dark and eerie.\n");
    printf("2. The right path, which is bright and inviting.\n");
    printf("Which path will you choose? (1 or 2): ");
}

int encounterCreature() {
    int creature = rand() % 2; // 0 for "friendly", 1 for "hostile"
    return creature;
}

void leftPath() {
    printf("\nYou take the left path...\n");
    int creature = encounterCreature();
    
    if (creature == 0) {
        printf("A friendly fairy appears!\n");
        printf("She offers you a magical potion to enhance your strength.\n");
    } else {
        printf("A fierce goblin jumps out at you!\n");
        printf("You must fight for your life!\n");
        int outcome = rand() % 2; // 0 for victory, 1 for defeat
        if (outcome == 0) {
            printf("You bravely defeat the goblin and find a treasure chest!\n");
        } else {
            printf("You were defeated! Try again next time!\n");
            exit(0); // End game
        }
    }
}

void rightPath() {
    printf("\nYou take the right path...\n");
    int treasure = rand() % 2; // 0 for no treasure, 1 for treasure
    
    if (treasure == 0) {
        printf("You stroll into a beautiful meadow but find no treasure.\n");
        printf("However, you feel at peace and gain a life point!\n");
    } else {
        printf("You discover a hidden treasure chest!\n");
        printf("You open it to find a pile of gold coins!\n");
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    printWelcome();

    char choice[10];
    forestPathChoices();
    
    fgets(choice, sizeof(choice), stdin);
    int pathChoice = atoi(choice);
    
    if (pathChoice == 1) {
        leftPath();
    } else if (pathChoice == 2) {
        rightPath();
    } else {
        printf("Invalid choice! Please choose 1 or 2!\n");
        exit(0); // End game if invalid choice
    }

    printf("\nCongratulations on your adventure! Would you like to play again? (yes/no): ");
    char replay[10];
    fgets(replay, sizeof(replay), stdin);

    if (replay[0] == 'y' || replay[0] == 'Y') {
        main(); // Start game again
    } else {
        printf("Thank you for playing! Until next time!\n");
    }

    return 0;
}