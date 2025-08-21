//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define X 1
#define O 2
#define EMPTY 0

int board[3][3] = {
    {EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY}
};

int player = X;
int computer = O;

void print_board() {
    printf("  1 | 2 | 3 \n");
    printf("  ---------\n");
    printf("  4 | 5 | 6 \n");
    printf("  ---------\n");
    printf("  7 | 8 | 9 \n");
}

void print_instructions() {
    printf("Welcome to Tic Tac Toe!\n");
    printf("Player 1 is 'X' and Player 2 is 'O'.\n");
    printf("Enter the number of the space where you'd like to place your piece.\n");
}

void play_game() {
    int move;

    print_board();
    print_instructions();

    while (1) {
        printf("Player %d, enter your move: ", player);
        scanf("%d", &move);

        if (board[move - 1][move - 1] == EMPTY) {
            board[move - 1][move - 1] = player;
        } else {
            printf("Invalid move! Try again.\n");
            continue;
        }

        print_board();

        if (check_win()) {
            printf("Player %d wins!", player);
            break;
        }

        if (check_tie()) {
            printf("It's a tie!");
            break;
        }

        computer_move();
        print_board();

        if (check_win()) {
            printf("Player %d wins!", computer);
            break;
        }

        if (check_tie()) {
            printf("It's a tie!");
            break;
        }

        player = (player == X) ? O : X;
    }
}

void computer_move() {
    int move = rand() % 9 + 1;

    while (board[move - 1][move - 1] != EMPTY) {
        move = rand() % 9 + 1;
    }

    board[move - 1][move - 1] = computer;
}

int check_win() {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
    }

    for (int i = 0; i < 3; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1;
        }
    }

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }

    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }

    return 0;
}

int check_tie() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }

    return 1;
}

int main() {
    srand(time(NULL));
    play_game();

    return 0;
}