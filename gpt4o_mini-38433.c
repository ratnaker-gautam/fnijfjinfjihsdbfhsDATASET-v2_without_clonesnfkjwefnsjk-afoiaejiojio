//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void intro() {
    printf("Welcome to the Magical Forest Adventure!\n");
    printf("In this cheerful land, friendly creatures await!\n");
    printf("Your quest is to find the enchanted rainbow flower!\n");
    printf("Type 'start' to begin your adventure!\n");
}

void forestPath() {
    printf("You find yourself on a cheerful path filled with singing birds and colorful flowers.\n");
}

void encounterFairy() {
    printf("A friendly fairy flutters before you, sparkling with magic!\n");
    printf("She offers to help you, but only if you answer a riddle:\n");
    printf("What has keys but can’t open locks? (Type your answer)\n");
}

void encounterUnicorn() {
    printf("You see a beautiful unicorn grazing in a meadow.\n");
    printf("Would you like to approach the unicorn? (yes/no)\n");
}

void castleScenario() {
    printf("You walk up to a glittering castle made of candy and jewels!\n");
    printf("A cheerful giant greets you and offers you a magical potion.\n");
    printf("Do you accept the potion? (yes/no)\n");
}

void success() {
    printf("Congratulations! You've successfully found the enchanted rainbow flower!\n");
    printf("You are now the hero of the Magical Forest!\n");
    printf("Thank you for playing!\n");
}

void playGame() {
    char command[100];
    int riddleCorrect = 0;

    forestPath();
    
    printf("What will you do? (explore/exit)\n");
    while (1) {
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "explore") == 0) {
            printf("You wander through the forest and stumble upon a fairy!\n");
            encounterFairy();
            while (!riddleCorrect) {
                fgets(command, sizeof(command), stdin);
                command[strcspn(command, "\n")] = 0;
                if (strcmp(command, "piano") == 0) {
                    printf("Correct! The fairy grants you a wish!\n");
                    riddleCorrect = 1;
                    break;
                } else {
                    printf("Wrong answer! Try again!\n");
                }
            }
            printf("The fairy points you towards a sparkling river.\n");
            printf("You can cross it or go back to explore more. (cross/back)\n");
        } 
        else if (strcmp(command, "cross") == 0) {
            printf("As you cross the river, you find a friendly unicorn!\n");
            encounterUnicorn();
            fgets(command, sizeof(command), stdin);
            command[strcspn(command, "\n")] = 0;
            if (strcmp(command, "yes") == 0) {
                printf("The unicorn takes you to a magical castle!\n");
                castleScenario();
                fgets(command, sizeof(command), stdin);
                command[strcspn(command, "\n")] = 0;
                if (strcmp(command, "yes") == 0) {
                    success();
                } else {
                    printf("You declined the potion and returned home with a heart full of joy!\n");
                }
            } else {
                printf("The unicorn gallops away, leaving you with fond memories!\n");
                printf("You return home, happy and smiling!\n");
            }
            break;
        } 
        else if (strcmp(command, "exit") == 0) {
            printf("Thank you for visiting the Magical Forest! Come back soon!\n");
            break;
        } 
        else {
            printf("Invalid command. Please type 'explore' or 'exit'.\n");
        }
    }
}

int main() {
    srand(time(NULL));
    intro();
    char start[10];
    fgets(start, sizeof(start), stdin);
    start[strcspn(start, "\n")] = 0;

    if (strcmp(start, "start") == 0) {
        playGame();
    } else {
        printf("Invalid input. Please restart the game and type 'start'.\n");
    }

    return 0;
}