//Falcon-180B DATASET v1.0 Category: Table Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    int table[SIZE][SIZE] = {{0}};
    int player_score = 0, computer_score = 0;
    int player_move, computer_move;
    int flag = 0;
    char again;

    srand(time(0));

    do {
        system("clear");
        printf("Player's Turn\n");
        player_move = rand() % SIZE;
        table[0][player_move] = 1;
        printf("You chose %d\n", player_move + 1);

        flag = 0;
        for (int i = 0; i < SIZE; i++) {
            if (table[0][i] == 1) {
                flag = 1;
                break;
            }
        }

        if (flag == 0) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        for (int i = 1; i < SIZE; i++) {
            computer_move = rand() % SIZE;

            while (table[i][computer_move] == 1) {
                computer_move = rand() % SIZE;
            }

            table[i][computer_move] = 2;
        }

        printf("Computer's Turn\n");
        for (int i = 0; i < SIZE; i++) {
            if (table[i][0] == 1 && table[i][1] == 2) {
                computer_score++;
                break;
            }
            else if (table[i][0] == 2 && table[i][1] == 1) {
                player_score++;
                break;
            }
        }

        printf("Score: You - %d, Computer - %d\n", player_score, computer_score);
        printf("Do you want to play again? (y/n): ");
        scanf("%c", &again);

    } while (again == 'y' || again == 'Y');

    return 0;
}