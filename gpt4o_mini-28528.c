//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void intro() {
    printf("****************************************\n");
    printf("Welcome to the Mystical Forest Adventure!\n");
    printf("****************************************\n");
    printf("You awaken in a dense forest with tall trees\n");
    printf("and a faint path leading in two directions.\n");
    printf("Do you choose to go left or right?\n");
}

void leftPath() {
    printf("You decided to go left...\n");
    printf("You encounter a wise old owl perched on a branch.\n");
    printf("The owl asks you a riddle: \"What has keys but can't open locks?\"\n");
    
    char answer[50];
    printf("Your answer: ");
    fgets(answer, sizeof(answer), stdin);
    answer[strcspn(answer, "\n")] = 0; // Remove newline character

    if (strcmp(answer, "A piano") == 0) {
        printf("Correct! The owl grants you a magic potion.\n");
    } else {
        printf("Wrong! The owl hoots with disappointment and flies away.\n");
    }
}

void rightPath() {
    printf("You chose the right path...\n");
    printf("Suddenly, a mischievous sprite appears!\n");
    printf("He offers you a choice: a treasure or a hint to escape the forest.\n");
    
    printf("Type 'treasure' for treasure or 'hint' for a hint: ");
    char choice[10];
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = 0; // Remove newline character

    if (strcmp(choice, "treasure") == 0) {
        printf("You've found a chest full of gold coins!\n");
    } else if (strcmp(choice, "hint") == 0) {
        printf("The sprite whispers, \"Follow the sound of the river to find your way out.\"\n");
    } else {
        printf("The sprite frowns and disappears in a puff of smoke.\n");
    }
}

void gameOver() {
    printf("You have reached a dead end. The forest has claimed another adventurer...\n");
    printf("Game Over!\n");
}

int main() {
    char choice[10];

    intro();

    while (1) {
        printf("Enter your choice (left/right/exit): ");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0; // Remove newline character

        if (strcmp(choice, "left") == 0) {
            leftPath();
        } else if (strcmp(choice, "right") == 0) {
            rightPath();
        } else if (strcmp(choice, "exit") == 0) {
            printf("Thank you for playing! Goodbye!\n");
            break;
        } else {
            printf("Invalid choice! Please type 'left', 'right', or 'exit'.\n");
            gameOver();
        }
    }

    return 0;
}