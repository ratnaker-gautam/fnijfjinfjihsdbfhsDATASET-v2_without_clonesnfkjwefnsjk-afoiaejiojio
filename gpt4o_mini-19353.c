//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

void clear_screen() {
    printf("\e[1;1H\e[2J");
}

void print_intro() {
    printf("====================================\n");
    printf("   WELCOME TO THE MAGICAL FOREST   \n");
    printf("====================================\n");
    printf("You find yourself at the edge of a mystical forest.\n");
    printf("Will you venture inside and explore its secrets?\n\n");
}

void enter_forest() {
    clear_screen();
    printf("You have entered the Magical Forest...\n");
    printf("The path ahead splits into two...\n");
    printf("1. The Left Path - Seems dark and eerie.\n");
    printf("2. The Right Path - Appears to be filled with light.\n");
}

void left_path() {
    clear_screen();
    printf("You chose the Left Path...\n");
    printf("Suddenly, a giant spider blocks your way!\n");
    printf("1. Fight the spider.\n");
    printf("2. Retreat to the fork in the road.\n");
}

void right_path() {
    clear_screen();
    printf("You chose the Right Path...\n");
    printf("You encounter a friendly fairy who offers you magic.\n");
    printf("1. Accept the magic.\n");
    printf("2. Politely decline.\n");
}

void end_game(const char *message) {
    printf("%s\n", message);
    printf("Thanks for playing!\n");
    exit(0);
}

int main() {
    char input[MAX_INPUT];

    print_intro();

    while (1) {
        enter_forest();
        printf("Choose (1 or 2): ");
        fgets(input, MAX_INPUT, stdin);
        if (input[0] == '1') {
            left_path();
            printf("Choose (1 or 2): ");
            fgets(input, MAX_INPUT, stdin);
            if (input[0] == '1') {
                end_game("You fought bravely but the spider was too strong. Game Over.");
            } else {
                continue; // Go back to the fork in the road
            }
        } else if (input[0] == '2') {
            right_path();
            printf("Choose (1 or 2): ");
            fgets(input, MAX_INPUT, stdin);
            if (input[0] == '1') {
                end_game("The magic transformed you into a glowing creature. You are free!");
            } else {
                end_game("The fairy disappears, and you find yourself lost in the forest forever. Game Over.");
            }
        } else {
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}