//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT 100

void introduction() {
    printf("Welcome to the Mystical Forest Adventure!\n");
    printf("You are a brave adventurer looking for treasure.\n");
    printf("Beware, as dangers lurk in the shadows!\n");
    printf("Make your choices wisely as you proceed.\n\n");
}

void forestPath() {
    char choice[MAX_INPUT];
    int event;

    printf("You find yourself at a fork in the path.\n");
    printf("To the left, you see a dark tunnel, and to the right, a sunny glade.\n");
    printf("Do you choose left or right? ");

    fgets(choice, MAX_INPUT, stdin);
    choice[strcspn(choice, "\n")] = 0; // Remove newline character

    if (strcmp(choice, "left") == 0) {
        event = rand() % 2;
        if (event == 0) {
            printf("You enter the dark tunnel and encounter a fierce wolf!\n");
            printf("Do you run or fight? ");
            fgets(choice, MAX_INPUT, stdin);
            choice[strcspn(choice, "\n")] = 0;

            if (strcmp(choice, "run") == 0) {
                printf("You manage to escape safely!\n");
            } else {
                printf("You bravely fight the wolf and win!\n");
                printf("You find a treasure chest filled with gold!\n");
            }
        } else {
            printf("The tunnel leads you to an underground lake!\n");
            printf("You swim across safely and find a way out.\n");
            printf("A treasure awaits you on the other side!\n");
        }
    } else {
        event = rand() % 2;
        if (event == 0) {
            printf("The sunny glade is beautiful, but suddenly a wild boar charges at you!\n");
            printf("Do you climb a tree or stand your ground? ");
            fgets(choice, MAX_INPUT, stdin);
            choice[strcspn(choice, "\n")] = 0;

            if (strcmp(choice, "climb") == 0) {
                printf("You quickly climb the tree and the boar loses interest!\n");
                printf("You find some magical berries on the tree that can heal you.\n");
            } else {
                printf("You stand your ground and scare the boar away!\n");
                printf("You discover an ancient stone with a map engraved on it!\n");
            }
        } else {
            printf("You enjoy the sunny glade and find beautiful flowers.\n");
            printf("One of the flowers glows mysteriously...\n");
            printf("It leads you to a hidden cave with a treasure trove inside!\n");
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    char playAgain[MAX_INPUT];

    introduction();

    do {
        forestPath();
        printf("\nDo you want to play again? (yes/no): ");
        fgets(playAgain, MAX_INPUT, stdin);
        playAgain[strcspn(playAgain, "\n")] = 0;
    } while (strcmp(playAgain, "yes") == 0);

    printf("Thank you for playing! Your adventure ends here.\n");
    return 0;
}