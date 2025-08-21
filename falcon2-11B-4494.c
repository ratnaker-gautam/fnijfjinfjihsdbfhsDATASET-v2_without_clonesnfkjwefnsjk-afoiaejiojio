//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void init_pong() {
    printf("Cyberpunk Pong Game\n");
    printf("Enter 1 to play as Player 1\n");
    printf("Enter 2 to play as Player 2\n");
}

void start_pong(int player) {
    if (player == 1) {
        printf("Player 1 wins!\n");
    } else if (player == 2) {
        printf("Player 2 wins!\n");
    } else {
        printf("Invalid player input\n");
    }
}

void move_paddle(int paddle, int direction) {
    if (direction == 1) {
        paddle += 1;
    } else if (direction == -1) {
        paddle -= 1;
    } else {
        printf("Invalid direction input\n");
    }
}

int main() {
    srand(time(NULL));
    int player1 = rand() % 2 + 1;
    int player2 = rand() % 2 + 1;
    printf("Player 1: %d\n", player1);
    printf("Player 2: %d\n", player2);
    init_pong();
    start_pong(player1);
    int paddle1 = 0;
    int paddle2 = 0;
    while (1) {
        int direction1 = rand() % 2 + 1;
        int direction2 = rand() % 2 + 1;
        move_paddle(paddle1, direction1);
        move_paddle(paddle2, direction2);
        if (paddle1 == 10 || paddle1 == -10 || paddle2 == 10 || paddle2 == -10) {
            start_pong(player2);
            break;
        }
    }
    return 0;
}