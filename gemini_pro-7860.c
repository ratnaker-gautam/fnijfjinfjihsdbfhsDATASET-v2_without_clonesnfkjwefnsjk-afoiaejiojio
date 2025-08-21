//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8

typedef struct {
    int x;
    int y;
} Move;

typedef struct {
    char board[SIZE][SIZE];
    int turn; // 0 for black, 1 for white
    int num_black;
    int num_white;
} Game;

Game game;

void init_game() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    game.board[i][j] = 'B';
                    game.num_black++;
                } else if (i > 4) {
                    game.board[i][j] = 'W';
                    game.num_white++;
                } else {
                    game.board[i][j] = ' ';
                }
            } else {
                game.board[i][j] = ' ';
            }
        }
    }
    game.turn = 0;
}

void print_board() {
    printf("   A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game.board[i][j]);
        }
        printf("\n");
    }
}

int valid_move(Move move) {
    if (move.x < 0 || move.x >= SIZE || move.y < 0 || move.y >= SIZE) {
        return 0;
    }
    if (game.board[move.x][move.y] != ' ') {
        return 0;
    }
    return 1;
}

int capture_piece(Move move) {
    int dx = (move.x - game.board[move.x][move.y]);
    int dy = (move.y - game.board[move.x][move.y]);
    int x = move.x + dx;
    int y = move.y + dy;
    while (game.board[x][y] != ' ') {
        x += dx;
        y += dy;
    }
    if (game.board[x][y] == 'B') {
        game.num_black--;
    } else if (game.board[x][y] == 'W') {
        game.num_white--;
    }
    game.board[x][y] = ' ';
    return 1;
}

int make_move(Move move) {
    if (!valid_move(move)) {
        return 0;
    }

    char piece = game.board[move.x][move.y];
    game.board[move.x][move.y] = ' ';

    if (abs(move.x - game.board[move.x][move.y]) == 2) {
        capture_piece(move);
    }

    game.board[move.x][move.y] = piece;

    if (piece == 'B' && move.x == 7) {
        game.board[move.x][move.y] = 'Q';
    } else if (piece == 'W' && move.x == 0) {
        game.board[move.x][move.y] = 'Q';
    }

    game.turn = !game.turn;

    return 1;
}

int get_move(Move *move) {
    char input[10];
    while (1) {
        printf("Enter your move (e.g. A1): ");
        scanf("%s", input);
        if (strlen(input) != 2) {
            printf("Invalid move. Please try again.\n");
            continue;
        }
        move->x = input[1] - '1';
        move->y = input[0] - 'A';
        if (!valid_move(*move)) {
            printf("Invalid move. Please try again.\n");
            continue;
        }
        break;
    }
    return 1;
}

int check_win() {
    if (game.num_black == 0) {
        return 1; // white wins
    } else if (game.num_white == 0) {
        return 2; // black wins
    } else {
        return 0; // game still in progress
    }
}

int main() {
    init_game();
    print_board();

    while (1) {
        if (game.turn == 0) {
            printf("Black's turn\n");
        } else {
            printf("White's turn\n");
        }

        Move move;
        get_move(&move);
        make_move(move);
        print_board();

        int winner = check_win();
        if (winner) {
            if (winner == 1) {
                printf("White wins!\n");
            } else {
                printf("Black wins!\n");
            }
            break;
        }
    }

    return 0;
}