//Falcon2-11B DATASET v1.0 Category: Chess AI ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK 2
#define EMPTY 0

typedef struct {
    int value;
    char piece;
} Piece;

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int turns;
    bool gameOver;
} Game;

void print_board(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == WHITE)
                printf("W ");
            else if (game->board[i][j] == BLACK)
                printf("B ");
            else
                printf(". ");
        }
        printf("\n");
    }
    printf("\n");
}

void move(Game *game, int from_row, int from_col, int to_row, int to_col) {
    if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE)
        return;
    if (to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE)
        return;
    if (game->board[from_row][from_col] == EMPTY)
        return;
    if (game->board[to_row][to_col]!= EMPTY)
        return;
    if (game->board[from_row][from_col] == game->turns) {
        game->board[to_row][to_col] = game->turns;
        game->turns = -game->turns;
    } else {
        game->board[to_row][to_col] = game->turns;
        game->turns = -game->turns;
    }
}

Piece get_piece(Game *game, int row, int col) {
    if (game->board[row][col] == WHITE)
        return (Piece){WHITE, 'W'};
    if (game->board[row][col] == BLACK)
        return (Piece){BLACK, 'B'};
    return (Piece){EMPTY, '.'};
}

Game make_new_game() {
    Game game;
    game.board[0][0] = WHITE;
    game.turns = WHITE;
    game.gameOver = false;
    return game;
}

bool is_valid_move(Game *game, int row, int col) {
    return (game->board[row][col] == EMPTY);
}

int get_possible_moves(Game *game, int *possible_moves, int max_moves) {
    int moves = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (is_valid_move(game, i, j)) {
                possible_moves[moves] = (i * BOARD_SIZE) + j;
                moves++;
            }
        }
    }
    return moves;
}

int evaluate_board(Game *game, int *score) {
    int black_pawns = 0;
    int white_pawns = 0;
    int black_rooks = 0;
    int white_rooks = 0;
    int black_queens = 0;
    int white_queens = 0;
    int black_bishops = 0;
    int white_bishops = 0;
    int black_knights = 0;
    int white_knights = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece piece = get_piece(game, i, j);
            if (piece.value == WHITE) {
                if (piece.piece == 'P')
                    white_pawns++;
                else if (piece.piece == 'R')
                    white_rooks++;
                else if (piece.piece == 'Q')
                    white_queens++;
                else if (piece.piece == 'B')
                    white_bishops++;
                else if (piece.piece == 'N')
                    white_knights++;
            } else if (piece.value == BLACK) {
                if (piece.piece == 'P')
                    black_pawns++;
                else if (piece.piece == 'R')
                    black_rooks++;
                else if (piece.piece == 'Q')
                    black_queens++;
                else if (piece.piece == 'B')
                    black_bishops++;
                else if (piece.piece == 'N')
                    black_knights++;
            }
        }
    }

    int score_value = 0;
    if (white_pawns == 0)
        score_value -= 100;
    if (black_pawns == 0)
        score_value += 100;
    if (white_pawns > 0 && black_pawns > 0)
        score_value -= 10 * abs(white_pawns - black_pawns);

    if (white_rooks + white_queens + white_bishops + white_knights > 0) {
        score_value += 100 * (white_rooks + white_queens + white_bishops + white_knights);
    }

    if (black_rooks + black_queens + black_bishops + black_knights > 0) {
        score_value -= 100 * (black_rooks + black_queens + black_bishops + black_knights);
    }

    if (white_queens > 0)
        score_value -= 900;
    if (black_queens > 0)
        score_value += 900;

    if (white_bishops > 0)
        score_value += 300;
    if (black_bishops > 0)
        score_value -= 300;

    if (white_knights > 0)
        score_value += 200;
    if (black_knights > 0)
        score_value -= 200;

    if (white_rooks > 0)
        score_value += 500;
    if (black_rooks > 0)
        score_value -= 500;

    if (white_pawns > 0)
        score_value -= 10;
    if (black_pawns > 0)
        score_value += 10;

    score[0] = score_value;
    return score_value;
}

bool is_game_over(Game *game) {
    if (game->gameOver)
        return true;
    int score[2] = {0, 0};
    int possible_moves = get_possible_moves(game, score, 100);
    if (possible_moves == 0) {
        int player = (game->turns == WHITE)? BLACK : WHITE;
        if (evaluate_board(game, score) > 0)
            game->gameOver = true;
        else if (evaluate_board(game, score) < 0)
            game->gameOver = true;
        game->turns = player;
        return true;
    }
    return false;
}

void make_move(Game *game, int from_row, int from_col, int to_row, int to_col) {
    move(game, from_row, from_col, to_row, to_col);
    if (is_game_over(game)) {
        return;
    }
}

int main() {
    Game game = make_new_game();
    int possible_moves[100];
    int possible_moves_size = 0;
    while (!game.gameOver) {
        print_board(&game);
        printf("Possible moves: ");
        possible_moves_size = get_possible_moves(&game, possible_moves, 100);
        for (int i = 0; i < possible_moves_size; i++) {
            printf("%d ", possible_moves[i]);
        }
        printf("\n");
        int move_number = -1;
        printf("Enter move number: ");
        scanf("%d", &move_number);
        if (move_number < possible_moves_size) {
            int from_row = possible_moves[move_number] / BOARD_SIZE;
            int from_col = possible_moves[move_number] % BOARD_SIZE;
            int to_row = -1;
            int to_col = -1;
            while (to_row == -1 || to_col == -1) {
                printf("Enter row: ");
                scanf("%d", &to_row);
                printf("Enter column: ");
                scanf("%d", &to_col);
                if (is_valid_move(&game, to_row, to_col)) {
                    break;
                }
            }
            make_move(&game, from_row, from_col, to_row, to_col);
        }
    }
    printf("Game over!\n");
    return 0;
}