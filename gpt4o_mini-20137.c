//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void introduction() {
    printf("Welcome to the Mystical Forest Adventure!\n");
    printf("You find yourself at the edge of a mysterious forest.\n");
    printf("Your mission is to explore the forest and find the hidden treasure.\n");
    printf("Be careful of the challenges that lie ahead!\n");
}

void forestEntry() {
    int choice;
    printf("\nYou can go:\n1. Left (towards the dark path)\n2. Right (towards the river)\n");
    printf("What do you choose? (1 or 2): ");
    scanf("%d", &choice);

    switch(choice) {
        case 1: // Dark Path
            printf("\nYou chose the dark path.\n");
            printf("Suddenly, a wild beast appears!\n");
            printf("1. Fight the beast\n2. Run away\n");
            scanf("%d", &choice);
            if (choice == 1) {
                printf("You bravely fought the beast and won!\n");
                treasureRoom();
            } else {
                printf("You ran away safely but missed the treasure.\n");
                gameOver();
            }
            break;
        case 2: // River
            printf("\nYou chose the path towards the river.\n");
            printf("While walking, you find a boat!\n");
            printf("1. Take the boat across the river\n2. Continue walking along the river\n");
            scanf("%d", &choice);
            if (choice == 1) {
                printf("The boat takes you to a hidden shore.\n");
                treasureRoom();
            } else {
                printf("Continuing along the river, you find nothing.\n");
                gameOver();
            }
            break;
        default:
            printf("Invalid choice. Please select 1 or 2.\n");
            forestEntry();
            break;
    }
}

void treasureRoom() {
    int choice;
    printf("\nYou have entered the Treasure Room!\n");
    printf("1. Open the treasure chest\n2. Leave the chest alone\n");
    printf("What do you do? (1 or 2): ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("You opened the chest and found a pile of gold!\n");
        printf("Congratulations, you are rich!\n");
    } else {
        printf("You chose not to open the chest, missing your chance for treasure.\n");
    }
    endGame();
}

void gameOver() {
    printf("\nGame Over! You have failed to find the treasure.\n");
    endGame();
}

void endGame() {
    printf("Thank you for playing!\n");
    exit(0);
}

int main() {
    srand(time(NULL));
    introduction();
    forestEntry();
    return 0;
}