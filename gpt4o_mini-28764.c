//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void pause() {
    printf("Press Enter to continue...");
    while (getchar() != '\n');
}

void welcome() {
    printf("Welcome to the Haunted House Simulator!\n");
    printf("You are about to enter a spooky world where every choice counts.\n");
    pause();
}

void room_one() {
    printf("\nYou are in the living room. It's dark and the air feels heavy.\n");
    printf("To your left, there is a door that creaks invitingly.\n");
    printf("To your right, there's an ancient fireplace with flickering shadows.\n");
    printf("What will you do?\n");
    printf("1. Enter the left door\n");
    printf("2. Approach the fireplace\n");
    int choice;
    scanf("%d", &choice);
    if (choice == 1) {
        room_two();
    } else {
        trap();
    }
}

void room_two() {
    printf("\nYou have entered a dusty library filled with old books.\n");
    printf("One book seems to shine with a ghostly light.\n");
    printf("In the corner, there is a stairway leading downstairs.\n");
    printf("What will you do?\n");
    printf("1. Read the glowing book\n");
    printf("2. Go downstairs\n");
    int choice;
    scanf("%d", &choice);
    if (choice == 1) {
        treasure();
    } else {
        end_game();
    }
}

void treasure() {
    printf("\nAs you read the book, a ghost appears!\n");
    printf("Surprisingly, it hands you a treasure chest!\n");
    printf("Congratulations! You've found the treasure of the haunted house!\n");
    printf("You've won the game!\n");
    exit(0);
}

void trap() {
    printf("\nAs you approach the fireplace, the shadows leap out and engulf you!\n");
    printf("You have fallen into a trap!\n");
    printf("Game Over!\n");
    exit(0);
}

void end_game() {
    printf("\nYou descend the stairway, but it seems to lead to nowhere.\n");
    printf("Suddenly, the ground collapses beneath you, and you fall...\n");
    printf("Game Over!\n");
    exit(0);
}

void play_again() {
    printf("\nWould you like to play again? (y/n): ");
    char choice;
    while ((choice = getchar()) == '\n');
    if (choice == 'y' || choice == 'Y') {
        welcome();
        room_one();
    } else {
        printf("Thank you for playing! Goodbye!\n");
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    welcome();
    room_one();
    play_again();
    return 0;
}