//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

int players[3];
int game(char *player1, char *player2, char *player3) {
    if (strcmp(player1, "Rock") == 0) {
        if (strcmp(player2, "Scissors") == 0) {
            return 1;
        }
        else if (strcmp(player3, "Paper") == 0) {
            return 1;
        }
        else {
            return 0;
        }
    }
    else if (strcmp(player1, "Paper") == 0) {
        if (strcmp(player2, "Rock") == 0) {
            return 1;
        }
        else if (strcmp(player3, "Scissors") == 0) {
            return 1;
        }
        else {
            return 0;
        }
    }
    else if (strcmp(player1, "Scissors") == 0) {
        if (strcmp(player2, "Paper") == 0) {
            return 1;
        }
        else if (strcmp(player3, "Rock") == 0) {
            return 1;
        }
        else {
            return 0;
        }
    }
    return 0;
}

int main() {
    printf("Enter your name: ");
    scanf("%s", players[0]);

    printf("Enter player 1's name: ");
    scanf("%s", players[1]);

    printf("Enter player 2's name: ");
    scanf("%s", players[2]);

    while (1) {
        printf("%s, enter your choice (Rock, Paper, Scissors): ", players[0]);
        char choice[3];
        scanf("%s", choice);

        if (strcmp(choice, "Rock") == 0) {
            printf("%s, enter your choice (Rock, Paper, Scissors): ", players[1]);
            char choice1[3];
            scanf("%s", choice1);

            printf("%s, enter your choice (Rock, Paper, Scissors): ", players[2]);
            char choice2[3];
            scanf("%s", choice2);

            int result = game(choice, choice1, choice2);
            if (result == 1) {
                printf("Congratulations, %s wins!\n", choice);
            }
            else if (result == 0) {
                printf("It's a draw!\n");
            }
            else {
                printf("Sorry, %s wins!\n", choice1);
            }
        }
        else if (strcmp(choice, "Paper") == 0) {
            printf("%s, enter your choice (Rock, Paper, Scissors): ", players[1]);
            char choice1[3];
            scanf("%s", choice1);

            printf("%s, enter your choice (Rock, Paper, Scissors): ", players[2]);
            char choice2[3];
            scanf("%s", choice2);

            int result = game(choice, choice1, choice2);
            if (result == 1) {
                printf("Congratulations, %s wins!\n", choice);
            }
            else if (result == 0) {
                printf("It's a draw!\n");
            }
            else {
                printf("Sorry, %s wins!\n", choice1);
            }
        }
        else if (strcmp(choice, "Scissors") == 0) {
            printf("%s, enter your choice (Rock, Paper, Scissors): ", players[1]);
            char choice1[3];
            scanf("%s", choice1);

            printf("%s, enter your choice (Rock, Paper, Scissors): ", players[2]);
            char choice2[3];
            scanf("%s", choice2);

            int result = game(choice, choice1, choice2);
            if (result == 1) {
                printf("Congratulations, %s wins!\n", choice);
            }
            else if (result == 0) {
                printf("It's a draw!\n");
            }
            else {
                printf("Sorry, %s wins!\n", choice1);
            }
        }
        else {
            printf("Invalid choice. Try again.\n");
        }
    }
}