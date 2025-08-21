//LLAMA2-13B DATASET v1.0 Category: Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

int main() {
    int magic_level = 0;
    char spell[50];
    char target[50];

    // Initialize magic level
    printf("Welcome to the world of magic! Your current level is 0.\n");

    // Ask the user for their name
    printf("What is your name? ");
    fgets(target, 50, stdin);

    // Ask the user for a spell
    printf("What is your spell? ");
    fgets(spell, 50, stdin);

    // Check if the spell is valid
    if (strlen(spell) > 20 || strlen(spell) < 5) {
        printf("Invalid spell. Try again.\n");
        return 1;
    }

    // Increment magic level
    magic_level++;

    // Cast the spell
    if (strcmp(spell, "fireball") == 0) {
        printf("You cast a fireball and hit the target! The flames engulf the area, dealing %d points of damage.\n", MAGIC_NUMBER);
    } else if (strcmp(spell, "healing") == 0) {
        printf("You cast a healing spell and the target's wounds are closed. They are now fully healed.\n");
    } else {
        printf("Invalid spell. Try again.\n");
        return 1;
    }

    // Ask the user to continue or quit
    printf("Do you want to continue (y/n)? ");
    char cont = getchar();

    if (cont == 'n') {
        printf("Goodbye! Your magic level is now %d.\n", magic_level);
        return 0;
    }

    return 1;
}