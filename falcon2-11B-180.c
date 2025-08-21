//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: accurate
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>

#define MAX_LEN 100
#define WIN 0
#define LOSE 1

int main() {
    char option[MAX_LEN], choice[MAX_LEN];
    char path[MAX_LEN];
    int choiceInt;

    // Initialize the game
    printf("Welcome to the Adventure Game!\n");
    printf("Do you want to play? (y/n): ");
    fgets(option, sizeof(option), stdin);
    option[strcspn(option, "\n")] = '\0';
    if (strcmp(option, "n") == 0) {
        return 0;
    } else if (strcmp(option, "y") == 0) {
        printf("You choose to start your adventure...\n");

        // Ask for the user's name
        printf("What is your name? ");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = '\0';

        // Create a path for the adventure
        printf("You are in a dark forest. You can either go left or right.\n");
        printf("Choose your path: ");
        fgets(path, sizeof(path), stdin);
        path[strcspn(path, "\n")] = '\0';

        // Logic for the adventure
        if (strcmp(path, "left") == 0) {
            printf("You chose to go left and found a magical sword!\n");
            printf("You win!\n");
        } else if (strcmp(path, "right") == 0) {
            printf("You chose to go right and got lost!\n");
            printf("You lose!\n");
        } else {
            printf("You did not follow the instructions. You lose!\n");
        }
    } else {
        printf("You did not follow the instructions. You lose!\n");
    }
    return 0;
}