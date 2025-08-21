//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {

    srand(time(NULL));
    int choice = 0, score = 0;
    char choice1[50], choice2[50];
    char name[50];
    int room = 0;

    printf("Welcome to the Text Adventure Game! \n");

    printf("Please enter your name: ");
    fgets(name, sizeof(name), stdin);

    printf("Hello %s, Welcome!\n", name);

    printf("You find yourself in a dark and damp forest. There are three paths in front of you. Which one will you take?\n");

    printf("1. The left path is lit by a bright moon.\n");
    printf("2. The right path is lit by a flickering torch.\n");
    printf("3. The middle path is shrouded in darkness.\n");

    printf("Please enter your choice (1, 2, 3): ");
    fgets(choice1, sizeof(choice1), stdin);

    while (choice!= 3) {
        if (strcmp(choice1, "1") == 0) {
            printf("You choose the left path. You see a clearing ahead.\n");
            printf("1. You walk into the clearing and find a castle.\n");
            printf("2. You walk around the clearing and find a lake.\n");
            printf("Please enter your choice (1, 2): ");
            fgets(choice2, sizeof(choice2), stdin);

            if (strcmp(choice2, "1") == 0) {
                printf("You enter the castle and find a dragon.\n");
                printf("1. You fight the dragon.\n");
                printf("2. You run away.\n");
                printf("Please enter your choice (1, 2): ");
                fgets(choice2, sizeof(choice2), stdin);

                if (strcmp(choice2, "1") == 0) {
                    printf("You fight the dragon and win! You gain 10 points.\n");
                    score += 10;
                } else {
                    printf("You run away and lose 5 points.\n");
                    score -= 5;
                }
            } else {
                printf("You walk around the clearing and find a lake.\n");
                printf("1. You decide to take a swim.\n");
                printf("2. You decide to catch fish.\n");
                printf("Please enter your choice (1, 2): ");
                fgets(choice2, sizeof(choice2), stdin);

                if (strcmp(choice2, "1") == 0) {
                    printf("You take a swim and lose 5 points.\n");
                    score -= 5;
                } else {
                    printf("You catch a fish and gain 5 points.\n");
                    score += 5;
                }
            }
        } else if (strcmp(choice1, "2") == 0) {
            printf("You choose the right path. You see a castle.\n");
            printf("1. You walk into the castle and find a dragon.\n");
            printf("2. You walk around the castle and find a lake.\n");
            printf("Please enter your choice (1, 2): ");
            fgets(choice2, sizeof(choice2), stdin);

            if (strcmp(choice2, "1") == 0) {
                printf("You enter the castle and find a dragon.\n");
                printf("1. You fight the dragon.\n");
                printf("2. You run away.\n");
                printf("Please enter your choice (1, 2): ");
                fgets(choice2, sizeof(choice2), stdin);

                if (strcmp(choice2, "1") == 0) {
                    printf("You fight the dragon and lose!\n");
                    score -= 10;
                } else {
                    printf("You run away and lose 5 points.\n");
                    score -= 5;
                }
            } else {
                printf("You walk around the castle and find a lake.\n");
                printf("1. You decide to take a swim.\n");
                printf("2. You decide to catch fish.\n");
                printf("Please enter your choice (1, 2): ");
                fgets(choice2, sizeof(choice2), stdin);

                if (strcmp(choice2, "1") == 0) {
                    printf("You take a swim and lose 5 points.\n");
                    score -= 5;
                } else {
                    printf("You catch a fish and gain 5 points.\n");
                    score += 5;
                }
            }
        } else if (strcmp(choice1, "3") == 0) {
            printf("You choose the middle path. You see a castle.\n");
            printf("1. You walk into the castle and find a dragon.\n");
            printf("2. You walk around the castle and find a lake.\n");
            printf("Please enter your choice (1, 2): ");
            fgets(choice2, sizeof(choice2), stdin);

            if (strcmp(choice2, "1") == 0) {
                printf("You enter the castle and find a dragon.\n");
                printf("1. You fight the dragon.\n");
                printf("2. You run away.\n");
                printf("Please enter your choice (1, 2): ");
                fgets(choice2, sizeof(choice2), stdin);

                if (strcmp(choice2, "1") == 0) {
                    printf("You fight the dragon and lose!\n");
                    score -= 10;
                } else {
                    printf("You run away and lose 5 points.\n");
                    score -= 5;
                }
            } else {
                printf("You walk around the castle and find a lake.\n");
                printf("1. You decide to take a swim.\n");
                printf("2. You decide to catch fish.\n");
                printf("Please enter your choice (1, 2): ");
                fgets(choice2, sizeof(choice2), stdin);

                if (strcmp(choice2, "1") == 0) {
                    printf("You take a swim and lose 5 points.\n");
                    score -= 5;
                } else {
                    printf("You catch a fish and gain 5 points.\n");
                    score += 5;
                }
            }
        } else {
            printf("Invalid choice. Please enter a valid choice (1, 2, 3).\n");
        }

        printf("Your current score is: %d\n", score);
        printf("Do you want to continue? (y/n): ");
        fgets(choice1, sizeof(choice1), stdin);
        if (strcmp(choice1, "y")!= 0) {
            printf("Thanks for playing!\n");
            break;
        }
    }

    return 0;
}