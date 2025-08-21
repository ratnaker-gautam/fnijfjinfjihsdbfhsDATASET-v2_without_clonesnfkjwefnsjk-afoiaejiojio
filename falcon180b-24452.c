//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void start_game(void);
void display_menu(void);
void travel(int choice);
void battle(int choice);
void trade(int choice);
void end_game(int status);

int main(void) {
    srand(time(NULL)); // Seed the random number generator
    int game_status = 1; // 1 = game in progress, 0 = game over

    start_game();

    return 0;
}

void start_game(void) {
    printf("Welcome to the Space Adventure!\n");
    printf("You are a space explorer traveling through the galaxy.\n");
    printf("Your mission is to explore new planets, battle alien creatures,\n");
    printf("and trade goods with other space travelers.\n");
    printf("Good luck on your journey!\n\n");
}

void display_menu(void) {
    printf("What would you like to do?\n");
    printf("1. Travel to a new planet\n");
    printf("2. Battle an alien creature\n");
    printf("3. Trade goods with another space traveler\n");
    printf("4. Quit the game\n");
}

void travel(int choice) {
    switch (choice) {
        case 1:
            printf("You travel to a new planet...\n");
            break;
        default:
            printf("Invalid option.\n");
            break;
    }
}

void battle(int choice) {
    switch (choice) {
        case 2:
            printf("You encounter an alien creature and engage in battle...\n");
            break;
        default:
            printf("Invalid option.\n");
            break;
    }
}

void trade(int choice) {
    switch (choice) {
        case 3:
            printf("You trade goods with another space traveler...\n");
            break;
        default:
            printf("Invalid option.\n");
            break;
    }
}

void end_game(int status) {
    if (status == 0) {
        printf("Game over.\n");
    } else {
        printf("Thanks for playing!\n");
    }
    exit(0);
}