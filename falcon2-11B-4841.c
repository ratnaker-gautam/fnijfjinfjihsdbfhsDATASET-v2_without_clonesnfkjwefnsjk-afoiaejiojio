//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    char name[20];
    int choice;
    int x, y;

    printf("Welcome to the Adventure Game!\n");
    printf("Please enter your name:\n");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Hello, %s!\n", name);
    printf("You are in a dark forest. There is a path to the left and a path to the right.\n");

    do {
        printf("> ");
        fflush(stdout);
        choice = getchar();
        if (choice == 'q') {
            break;
        }

        switch (choice) {
            case 'l':
                printf("You decide to go left.\n");
                x = rand() % 10;
                if (x == 0) {
                    printf("You found a treasure chest!\n");
                } else {
                    printf("You stumble upon a group of goblins.\n");
                    printf("Do you want to fight or run away? (f/r): ");
                    fflush(stdout);
                    char fight_or_run = getchar();
                    if (fight_or_run == 'f') {
                        printf("You fight the goblins.\n");
                    } else if (fight_or_run == 'r') {
                        printf("You decide to run away.\n");
                    } else {
                        printf("Invalid input.\n");
                    }
                }
                break;
            case 'r':
                printf("You decide to go right.\n");
                x = rand() % 10;
                if (x == 0) {
                    printf("You found a treasure chest!\n");
                } else {
                    printf("You stumble upon a group of goblins.\n");
                    printf("Do you want to fight or run away? (f/r): ");
                    fflush(stdout);
                    char fight_or_run = getchar();
                    if (fight_or_run == 'f') {
                        printf("You fight the goblins.\n");
                    } else if (fight_or_run == 'r') {
                        printf("You decide to run away.\n");
                    } else {
                        printf("Invalid input.\n");
                    }
                }
                break;
            default:
                printf("Invalid input.\n");
        }
    } while (choice!= 'q');

    printf("Thank you for playing!\n");
    return 0;
}