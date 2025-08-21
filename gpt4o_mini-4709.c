//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

void clear_screen() {
    // Clear the console screen
    printf("\033[H\033[J");
}

void print_intro() {
    clear_screen();
    printf("Welcome to the Adventure of the Forgotten Castle!\n\n");
    printf("You find yourself standing in front of a dilapidated castle.\n");
    printf("Legends say it holds treasures and secrets from ancient times.\n");
    printf("What will you do?\n");
}

void display_choices() {
    printf("1. Enter the castle\n");
    printf("2. Explore the surroundings\n");
    printf("3. Leave the area\n");
}

void enter_castle() {
    clear_screen();
    printf("You step inside the castle and a chill runs down your spine.\n");
    printf("The dim light reveals an ancient hall with two doors.\n");
    printf("Which door will you choose?\n");
    printf("1. The door to the left\n");
    printf("2. The door to the right\n");
    
    char choice[MAX_INPUT];
    fgets(choice, MAX_INPUT, stdin);

    if (strcmp(choice, "1\n") == 0) {
        printf("You enter the room and find a sleeping dragon!\n");
        printf("Do you want to:\n");
        printf("1. Sneak past the dragon\n");
        printf("2. Attempt to wake it up\n");
        fgets(choice, MAX_INPUT, stdin);
        if (strcmp(choice, "1\n") == 0) {
            printf("You successfully sneak past the dragon and find a treasure chest!\n");
        }
        else {
            printf("The dragon wakes up and chases you out of the castle!\n");
        }
    } else if (strcmp(choice, "2\n") == 0) {
        printf("You enter a library filled with ancient books. There’s a mysterious book glowing on a pedestal.\n");
        printf("Do you want to read the book?\n");
        printf("1. Yes\n");
        printf("2. No\n");
        fgets(choice, MAX_INPUT, stdin);
        if (strcmp(choice, "1\n") == 0) {
            printf("The book reveals the secrets of the castle. You are now the keeper of its knowledge!\n");
        } else {
            printf("You leave the library, but the knowledge remains hidden.\n");
        }
    } else {
        printf("You cannot choose that door. The castle seems to swallow the choice...\n");
    }
}

void explore_surroundings() {
    clear_screen();
    printf("You wander around the castle grounds.\n");
    printf("In the bushes, you find an old, rusted sword.\n");
    printf("Do you want to:\n");
    printf("1. Take the sword\n");
    printf("2. Leave it\n");
    
    char choice[MAX_INPUT];
    fgets(choice, MAX_INPUT, stdin);
    
    if (strcmp(choice, "1\n") == 0) {
        printf("The sword might help you in the castle. You feel braver now!\n");
    } else {
        printf("You leave the sword behind and continue your exploration.\n");
    }
}

void leave_area() {
    clear_screen();
    printf("You have decided to leave the area.\n");
    printf("With a heavy heart, you step away from the forgotten castle...\n");
}

int main() {
    char choice[MAX_INPUT];

    print_intro();

    while (1) {
        display_choices();
        printf("What will you do? ");
        fgets(choice, MAX_INPUT, stdin);

        if (strcmp(choice, "1\n") == 0) {
            enter_castle();
        } else if (strcmp(choice, "2\n") == 0) {
            explore_surroundings();
        } else if (strcmp(choice, "3\n") == 0) {
            leave_area();
            break; // Exit the game
        } else {
            printf("Invalid choice. Please try again.\n");
        }

        printf("\nPress enter to continue...\n");
        fgets(choice, MAX_INPUT, stdin);
    }

    return 0;
}