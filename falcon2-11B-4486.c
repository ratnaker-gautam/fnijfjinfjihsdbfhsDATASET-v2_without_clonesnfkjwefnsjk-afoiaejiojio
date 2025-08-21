//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Create a board with 10 squares
    int board[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    int current_player = 0; // 0 for rabbit, 1 for deer
    int dice = 0;
    int turn = 0;
    int player1_score = 0;
    int player2_score = 0;

    // Loop until the game ends
    while (turn < 10) {
        // Print the current board
        printf("Board: ");
        for (int i = 0; i < 10; i++) {
            printf("%d ", board[i]);
        }
        printf("\n");

        // Print the current player
        if (current_player == 0) {
            printf("Player 1: Rabbit\n");
        } else {
            printf("Player 2: Deer\n");
        }

        // Roll the dice
        srand(time(NULL));
        dice = rand() % 6 + 1;
        printf("Dice roll: %d\n", dice);

        // Move the player's animal
        if (current_player == 0) {
            board[dice] = 1;
            current_player = 1;
            printf("Player 1's turn. Dice roll: %d. Rabbit moved to square %d.\n", dice, dice);
        } else {
            board[dice] = 2;
            current_player = 0;
            printf("Player 2's turn. Dice roll: %d. Deer moved to square %d.\n", dice, dice);
        }

        // Check if the game has ended
        if (dice == 10) {
            if (current_player == 0) {
                player1_score++;
            } else {
                player2_score++;
            }
            printf("Player %d wins!\n", current_player);
            break;
        }

        // Increment turn
        turn++;
    }

    // Print the final scores
    printf("Final scores: Player 1: %d, Player 2: %d\n", player1_score, player2_score);

    return 0;
}