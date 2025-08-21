//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

typedef struct game_state {
    int board[10][10];
    int player_turn;
    int num_moves;
} game_state;

game_state new_game() {
    game_state state;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            state.board[i][j] = 0;
        }
    }
    state.player_turn = 0;
    state.num_moves = 0;
    return state;
}

void print_board(game_state state) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%d ", state.board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void make_move(game_state state, int row, int col, int piece) {
    if (state.board[row][col]!= 0) {
        printf("This cell is already occupied!\n");
        return;
    }
    state.board[row][col] = piece;
    state.num_moves++;
}

int check_win(game_state state, int piece) {
    int win_count = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (state.board[i][j] == piece) {
                win_count++;
            }
        }
    }
    if (win_count == 1 && piece == state.player_turn) {
        printf("Congratulations! You won the game!\n");
        return 1;
    } else if (win_count == -1 &&!state.player_turn) {
        printf("Sorry, you lost the game.\n");
        return -1;
    }
    return 0;
}

int main() {
    game_state state = new_game();
    srand(time(NULL));
    int player_turn = 0;
    int piece = 0;
    int row = 0;
    int col = 0;
    int move_made = 0;
    int game_over = 0;
    while (!game_over) {
        print_board(state);
        printf("Player %d's turn\n", state.player_turn + 1);
        printf("Enter row and column (separated by a space): ");
        scanf("%d %d", &row, &col);
        while (move_made == 0) {
            printf("Enter the piece to move: ");
            scanf("%d", &piece);
            if (piece == 0) {
                printf("Invalid input.\n");
                continue;
            }
            move_made = 1;
        }
        make_move(state, row, col, piece);
        if (check_win(state, piece)) {
            game_over = 1;
        }
        if (state.num_moves % 2 == 0) {
            player_turn = 0;
        } else {
            player_turn = 1;
        }
    }
    return 0;
}