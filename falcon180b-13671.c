//Falcon-180B DATASET v1.0 Category: Table Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL)); //initialize the random seed
    int player_score = 0;
    int computer_score = 0;
    int choice;
    char play_again;

    do {
        system("clear"); //clear the console
        printf("Welcome to the Happy Table Game!\n\n");
        printf("You will roll a dice and your score will increase by the number you rolled.\n");
        printf("The first player to reach a score of 10 wins the game.\n\n");
        printf("Press 1 to roll the dice.\n");
        printf("Press 2 to see your current score.\n");
        printf("Press 3 to see the computer's current score.\n");
        printf("Press 4 to quit.\n\n");

        scanf("%d", &choice);

        switch(choice) {
            case 1:
                int dice_number = rand() % 6 + 1; //roll a dice
                printf("You rolled a %d!\n", dice_number);
                player_score += dice_number;
                break;
            case 2:
                printf("Your current score is: %d\n", player_score);
                break;
            case 3:
                computer_score += rand() % 6 + 1; //the computer rolls a dice and increases its score
                printf("The computer's current score is: %d\n", computer_score);
                break;
            case 4:
                printf("Thanks for playing! See you next time!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }

        if(player_score >= 10) {
            printf("Congratulations! You won the game!\n");
            exit(0);
        } else if(computer_score >= 10) {
            printf("Sorry, you lost the game.\n");
            exit(0);
        }

    } while(play_again == 'y' || play_again == 'Y');

    return 0;
}