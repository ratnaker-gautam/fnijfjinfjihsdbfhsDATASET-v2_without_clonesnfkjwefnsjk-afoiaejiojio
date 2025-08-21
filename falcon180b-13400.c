//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: artistic
#include <stdio.h>

// Function Prototypes
void startGame(void);
void displayMenu(void);
void playGame(void);
void endGame(void);

int main(void) {
    startGame();
    return 0;
}

// Function Definitions
void startGame(void) {
    printf("Welcome to the Intergalactic Space Adventure!\n");
    printf("You are a space explorer on a mission to discover new planets.\n");
    printf("Your journey begins now.\n");
}

void displayMenu(void) {
    printf("What would you like to do?\n");
    printf("1. Explore a new planet\n");
    printf("2. Return to your ship\n");
    printf("3. Quit\n");
}

void playGame(void) {
    int choice;

    do {
        displayMenu();
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("You land on a new planet.\n");
                printf("The planet is covered in lush green forests and crystal clear lakes.\n");
                printf("As you explore further, you discover a hidden cave filled with sparkling gems.\n");
                printf("You collect some gems and continue your exploration.\n");
                break;

            case 2:
                printf("You return to your ship and set course for the next planet.\n");
                break;

            case 3:
                printf("Thank you for playing Intergalactic Space Adventure!\n");
                endGame();
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while(choice!= 3);
}

void endGame(void) {
    printf("Your space adventure has come to an end.\n");
    printf("Thank you for playing!\n");
}