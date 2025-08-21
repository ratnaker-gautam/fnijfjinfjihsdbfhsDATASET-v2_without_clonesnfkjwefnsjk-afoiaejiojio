//Falcon2-11B DATASET v1.0 Category: Terminal Based Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL)); // seed random number generator

    int choice = 0;
    int score = 0;

    while (choice!= 3) {
        printf("Welcome to the surprise game!\n");
        printf("Choose from the following options:\n");
        printf("1. Rock, Paper, Scissors\n");
        printf("2. Guess the Number\n");
        printf("3. Exit Game\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Rock, Paper, Scissors!\n");
                printf("Rock, Paper, or Scissors? ");
                scanf("%d", &choice);

                if (choice == 1) {
                    if (rand() % 2) {
                        printf("You chose Rock. Computer chose Scissors. You win!\n");
                        score++;
                    } else {
                        printf("You chose Rock. Computer chose Rock. It's a tie!\n");
                    }
                } else if (choice == 2) {
                    if (rand() % 2) {
                        printf("You chose Paper. Computer chose Scissors. You win!\n");
                        score++;
                    } else {
                        printf("You chose Paper. Computer chose Paper. It's a tie!\n");
                    }
                } else if (choice == 3) {
                    printf("You chose Scissors. Computer chose Rock. You lose!\n");
                }

                printf("Your score is %d\n", score);
                break;
            case 2:
                int number = rand() % 10 + 1;
                printf("Guess the number between 1 and 10: ");
                scanf("%d", &choice);

                if (choice == number) {
                    printf("You guessed correctly! Your score is %d\n", score + 1);
                } else {
                    printf("Sorry, your guess was wrong. Your score is %d\n", score);
                }
                break;
            case 3:
                printf("Thanks for playing!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}