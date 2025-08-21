//GPT-4o-mini DATASET v1.0 Category: Game ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 50

void printWelcome() {
    printf("Welcome to the Mystic Forest Adventure!\n");
    printf("In this game, you will navigate through a mystical forest.\n");
    printf("Your choices will determine the outcome of your adventure.\n\n");
}

void waitForInput() {
    printf("Press Enter to continue...");
    while (getchar() != '\n'); // Wait for user to press Enter
}

void choosePath(int *health) {
    char input[MAX_INPUT_LENGTH];
    printf("\nYou are at a fork in the road. You can go:\n");
    printf("1. Left towards the dark woods.\n");
    printf("2. Right towards the sunny meadow.\n");
    printf("Which path do you choose? (Enter 1 or 2): ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    
    if (strcmp(input, "1\n") == 0) {
        printf("\nYou venture into the dark woods... It's eerie and quiet.\n");
        printf("Suddenly, a wild bear appears! You have two choices:\n");
        printf("1. Run away.\n");
        printf("2. Try to tame the bear.\n");
        printf("What do you do? (Enter 1 or 2): ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        
        if (strcmp(input, "1\n") == 0) {
            printf("\nYou run as fast as you can! The bear chases you!\n");
            *health -= 20;
            printf("You managed to escape, but you lost some health. Your health is now %d.\n", *health);
        } else {
            printf("\nYou try to tame the bear... Surprisingly, it works!\n");
            printf("You now have a bear companion for your journey!\n");
        }
    } else if (strcmp(input, "2\n") == 0) {
        printf("\nYou stroll into the sunny meadow. It's serene.\n");
        printf("You find a magical flower that offers you a choice:\n");
        printf("1. Pick the flower for a health boost.\n");
        printf("2. Leave the flower and continue.\n");
        printf("What do you do? (Enter 1 or 2): ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        
        if (strcmp(input, "1\n") == 0) {
            printf("\nThe flower gives you magical healing powers!\n");
            *health += 30;
            printf("Your health is now %d.\n", *health);
        } else {
            printf("\nYou decide to leave the flower untouched. Wise choice!\n");
        }
    } else {
        printf("\nInvalid choice. Please try again.\n");
        choosePath(health);
    }
}

void encounterMystic(int health) {
    if (health <= 0) {
        printf("\nYou are too weak to continue your adventure...\n");
        printf("Game Over.\n");
    } else {
        printf("\nYou encounter a mystic sage who offers you wisdom...\n");
        printf("1. Listen to his advice.\n");
        printf("2. Ignore him and move on.\n");
        printf("What do you do? (Enter 1 or 2): ");
        
        char input[MAX_INPUT_LENGTH];
        fgets(input, MAX_INPUT_LENGTH, stdin);
        
        if (strcmp(input, "1\n") == 0) {
            printf("\nThe sage shares profound wisdom, enhancing your abilities!\n");
            printf("You feel rejuvenated and more aware of your surroundings.\n");
        } else {
            printf("\nIgnoring the sage, you continue your journey uninformed...\n");
        }
    }
}

int main() {
    int health = 100;
    char choice[MAX_INPUT_LENGTH];

    printWelcome();
    waitForInput();

    while(health > 0) {
        choosePath(&health);
        encounterMystic(health);
        printf("\nDo you want to continue your adventure? (yes/no): ");
        fgets(choice, MAX_INPUT_LENGTH, stdin);

        if (strcmp(choice, "no\n") == 0) {
            printf("Thank you for playing! Your adventure ends here.\n");
            break;
        }
    }

    if (health <= 0) {
        printf("\nYou have succumbed to your wounds. Your adventure ends here.\n");
    }

    return 0;
}