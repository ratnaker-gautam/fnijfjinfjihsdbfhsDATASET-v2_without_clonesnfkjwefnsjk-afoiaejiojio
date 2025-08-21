//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printDiceFace(int face) {
    switch (face) {
        case 1:
            printf("-------\n");
            printf("|     |\n");
            printf("|  *  |\n");
            printf("|     |\n");
            printf("-------\n");
            break;
        case 2:
            printf("-------\n");
            printf("| *   |\n");
            printf("|     |\n");
            printf("|   * |\n");
            printf("-------\n");
            break;
        case 3:
            printf("-------\n");
            printf("| *   |\n");
            printf("|  *  |\n");
            printf("|   * |\n");
            printf("-------\n");
            break;
        case 4:
            printf("-------\n");
            printf("| * * |\n");
            printf("|     |\n");
            printf("| * * |\n");
            printf("-------\n");
            break;
        case 5:
            printf("-------\n");
            printf("| * * |\n");
            printf("|  *  |\n");
            printf("| * * |\n");
            printf("-------\n");
            break;
        case 6:
            printf("-------\n");
            printf("| * * |\n");
            printf("| * * |\n");
            printf("| * * |\n");
            printf("-------\n");
            break;
        default:
            printf("Invalid dice face!\n");
            break;
    }
}

int rollDice() {
    return rand() % 6 + 1;
}

void welcomeMessage() {
    printf("Welcome to the Dice Roller Game!\n");
    printf("Press 'r' to roll the dice or 'q' to quit.\n");
}

void promptUser() {
    printf("Roll the dice? (r/q): ");
}

int main() {
    char input;
    int dice;
    
    srand(time(0)); // Seed the random number generator
    
    welcomeMessage();
    
    while (1) {
        promptUser();
        input = getchar();
        
        while (getchar() != '\n'); // Clear the input buffer
        
        if (input == 'q') {
            printf("Thanks for playing! Goodbye!\n");
            break;
        } else if (input == 'r') {
            dice = rollDice();
            printf("You rolled a %d!\n", dice);
            printDiceFace(dice);
        } else {
            printf("Invalid input! Please enter 'r' or 'q'.\n");
        }
    }
    
    return 0;
}