//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT_LENGTH 100

void display_intro();
void first_room();
void second_room();
void third_room();
void final_room();
void clear_screen();
void pause();

int main() {
    srand(time(NULL)); // Seed random number generator
    display_intro();
    first_room();
    return 0;
}

void display_intro() {
    clear_screen();
    printf("Welcome to the Haunted House Simulator!\n");
    printf("You are about to enter a spooky mansion filled with ghosts and mysteries.\n");
    printf("Can you survive the night?\n");
    pause();
}

void first_room() {
    char choice[MAX_INPUT_LENGTH];
    clear_screen();

    printf("You find yourself in the dark entry hall of the haunted house.\n");
    printf("There is a dimly lit staircase leading up and a door to the left.\n");
    printf("What do you want to do? (type 'up' to go upstairs, 'left' to go through the door)\n");

    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = 0; // Remove newline character

    if (strcmp(choice, "up") == 0) {
        clear_screen();
        second_room();
    } else if (strcmp(choice, "left") == 0) {
        clear_screen();
        third_room();
    } else {
        printf("That's not a valid choice! Try again.\n");
        pause();
        first_room();
    }
}

void second_room() {
    char choice[MAX_INPUT_LENGTH];
    clear_screen();

    printf("You ascend the staircase to a dusty old library.\n");
    printf("There are shelves filled with ancient books, and a mysterious book is glowing.\n");
    printf("What do you want to do? (type 'read' to read the glowing book, 'down' to go back down)\n");

    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = 0; // Remove newline character

    if (strcmp(choice, "read") == 0) {
        clear_screen();
        printf("As you read the book, a ghost appears and grants you a wish!\n");
        printf("Congratulations! You have won the game!\n");
    } else if (strcmp(choice, "down") == 0) {
        clear_screen();
        first_room();
    } else {
        printf("That's not a valid choice! Try again.\n");
        pause();
        second_room();
    }
}

void third_room() {
    char choice[MAX_INPUT_LENGTH];
    clear_screen();

    printf("You enter a dusty kitchen filled with broken dishes and eerie shadows.\n");
    printf("There is a door to the right leading to the cellar and a window on the back wall.\n");
    printf("What do you want to do? (type 'cellar' to go to the cellar, 'window' to look out the window)\n");

    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = 0; // Remove newline character

    if (strcmp(choice, "cellar") == 0) {
        clear_screen();
        final_room();
    } else if (strcmp(choice, "window") == 0) {
        clear_screen();
        printf("You look out the window and see a ghost wave at you.\n");
        printf("Suddenly, you feel a chill down your spine and decide to go back!\n");
        pause();
        first_room();
    } else {
        printf("That's not a valid choice! Try again.\n");
        pause();
        third_room();
    }
}

void final_room() {
    char choice[MAX_INPUT_LENGTH];
    clear_screen();

    printf("You descend into the dark, damp cellar full of cobwebs and strange noises.\n");
    printf("Suddenly, you see a glowing treasure chest!\n");
    printf("What do you want to do? (type 'open' to open the chest, 'back' to go upstairs)\n");

    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = 0; // Remove newline character

    if (strcmp(choice, "open") == 0) {
        clear_screen();
        printf("As you open the chest, a swarm of bats flies out!\n");
        printf("You have been scared to death!\n");
    } else if (strcmp(choice, "back") == 0) {
        clear_screen();
        first_room();
    } else {
        printf("That's not a valid choice! Try again.\n");
        pause();
        final_room();
    }
}

void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape code to clear screen
}

void pause() {
    printf("Press Enter to continue...\n");
    getchar();
}