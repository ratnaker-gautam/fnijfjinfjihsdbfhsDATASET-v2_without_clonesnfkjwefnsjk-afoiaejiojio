//Falcon-180B DATASET v1.0 Category: Table Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} point;

void draw_board(int board[3][3]) {
    printf("   0 1 2\n");
    for (int i = 0; i < 3; i++) {
        printf("%d ", i);
        for (int j = 0; j < 3; j++) {
            printf(" %d ", board[i][j]);
        }
        printf("\n");
    }
}

int check_winner(int board[3][3]) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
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

int main() {
    srand(time(NULL));
    int board[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    char players[2] = {'X', 'O'};
    int current_player = 0;

    draw_board(board);

    while (!check_winner(board)) {
        int choice;
        printf("Player %c's turn:\n", players[current_player]);
        printf("Enter your choice (0-8): ");
        scanf("%d", &choice);

        if (choice >= 0 && choice <= 8) {
            point p = {choice / 3, choice % 3};
            if (board[p.x][p.y] == 0) {
                board[p.x][p.y] = players[current_player];
            } else {
                printf("Invalid move!\n");
            }
        } else {
            printf("Invalid move!\n");
        }

        draw_board(board);
        current_player = (current_player + 1) % 2;
    }

    printf("Game over!\n");
    draw_board(board);

    return 0;
}