//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int choice;
    int score = 0;
    int lives = 3;

    printf("Welcome to the Haunted House!\n");
    printf("You have %d lives.\n", lives);

    while(lives > 0) {
        printf("\nWhat would you like to do?\n");
        printf("1. Enter a room\n");
        printf("2. Use an item\n");
        printf("3. Check your score\n");
        printf("4. Quit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                int room_number = rand() % 10 + 1;
                printf("You enter Room %d.\n", room_number);

                if(room_number == 4 || room_number == 7 || room_number == 9) {
                    printf("You find a key!\n");
                    score += 10;
                } else if(room_number == 5 || room_number == 6 || room_number == 8) {
                    printf("You find a potion!\n");
                    score += 5;
                } else {
                    printf("You find nothing.\n");
                }
                break;

            case 2:
                if(score >= 5) {
                    printf("You use a potion and feel better.\n");
                    score -= 5;
                } else {
                    printf("You don't have a potion.\n");
                }
                break;

            case 3:
                printf("Your score is %d.\n", score);
                break;

            case 4:
                printf("Thanks for playing! Your final score is %d.\n", score);
                return 0;

            default:
                printf("Invalid choice.\n");
        }

        if(score >= 50) {
            printf("Congratulations! You've escaped the Haunted House!\n");
            return 0;
        }
    }

    printf("You've run out of lives. Game over.\n");
    return 0;
}