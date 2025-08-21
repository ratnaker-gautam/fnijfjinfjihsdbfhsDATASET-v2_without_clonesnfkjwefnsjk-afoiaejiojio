//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

void print_instructions() {
    printf("Welcome to the Mysterious Cave Adventure!\n");
    printf("You will make choices that affect your fate.\n");
    printf("Type your choice and press Enter.\n");
    printf("To exit anytime, just type 'exit'.\n\n");
}

void cave_exploration() {
    char input[MAX_INPUT];
    int has_torch = 0;
    
    printf("You enter the dark cave, you see paths leading left and right.\n");

    while (1) {
        printf("Do you want to go left or right? ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            printf("You have exited the game. Goodbye!\n");
            break;
        }
        
        if (strcmp(input, "left") == 0) {
            printf("You find a shiny torch! You can now see better.\n");
            has_torch = 1;
        } else if (strcmp(input, "right") == 0) {
            if (has_torch) {
                printf("With your torch, you see a treasure chest!\n");
                printf("Do you want to open it? (yes/no): ");
                fgets(input, MAX_INPUT, stdin);
                input[strcspn(input, "\n")] = 0; // Remove newline character
                
                if (strcmp(input, "yes") == 0) {
                    printf("You found a pile of gold! You win!\n");
                } else {
                    printf("You decided not to open the chest, moving on...\n");
                }
            } else {
                printf("It's too dark to see, you stumble and fall. Game over.\n");
            }
            break; // End after exploring right
        } else {
            printf("Invalid direction! Please choose 'left' or 'right'.\n");
        }
    }
}

int main() {
    print_instructions();
    cave_exploration();
    return 0;
}