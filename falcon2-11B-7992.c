//Falcon2-11B DATASET v1.0 Category: Chess AI ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_DEPTH 4
#define INF 1000000

// Structure to represent a board state
typedef struct board_t {
    int board[8][8];
    int player_turn;
    int moves[8][8];
    int game_over;
} board_t;

// Function to print the board state
void print_board(board_t* board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board->board[i][j] == 0)
                printf(" _ ");
            else if (board->board[i][j] == 1)
                printf(" o ");
            else
                printf(" x ");
            if (i % 3 == 2 && j % 3 == 2)
                printf(" | ");
        }
        printf("\n");
        if (i % 3 == 2)
            printf("-----------------------\n");
    }
    printf("\n");
}

// Function to make a move on the board
void make_move(board_t* board, int row, int col) {
    board->board[row][col] = board->player_turn;
    board->moves[row][col] = 1;
    if (board->player_turn == 1) {
        board->player_turn = 2;
    } else {
        board->player_turn = 1;
    }
}

// Function to check if the game is over
bool check_game_over(board_t* board) {
    // Check for a draw
    if (board->game_over == 1)
        return true;
    else if (board->game_over == 2)
        return false;
    else {
        for (int i = 0; i < 8; i++) {
            if (board->board[i][0] == board->board[i][1] && board->board[i][1] == board->board[i][2] && board->board[i][0]!= 0) {
                board->game_over = 1;
                return true;
            }
            if (board->board[0][i] == board->board[1][i] && board->board[1][i] == board->board[2][i] && board->board[0][i]!= 0) {
                board->game_over = 1;
                return true;
            }
            if (board->board[0][i] == board->board[3][i] && board->board[3][i] == board->board[6][i] && board->board[0][i]!= 0) {
                board->game_over = 1;
                return true;
            }
            if (board->board[i][0] == board->board[i][3] && board->board[i][3] == board->board[i][6] && board->board[i][0]!= 0) {
                board->game_over = 1;
                return true;
            }
        }
        // Check for a win
        for (int i = 0; i < 8; i++) {
            if (board->board[i][0] == board->board[i][1] && board->board[i][1] == board->board[i][2] && board->board[i][0]!= 0) {
                board->game_over = 2;
                return false;
            }
            if (board->board[0][i] == board->board[1][i] && board->board[1][i] == board->board[2][i] && board->board[0][i]!= 0) {
                board->game_over = 2;
                return false;
            }
            if (board->board[0][i] == board->board[3][i] && board->board[3][i] == board->board[6][i] && board->board[0][i]!= 0) {
                board->game_over = 2;
                return false;
            }
            if (board->board[i][0] == board->board[i][3] && board->board[i][3] == board->board[i][6] && board->board[i][0]!= 0) {
                board->game_over = 2;
                return false;
            }
        }
    }
    return false;
}

// Function to make a move using minimax algorithm
int make_move_minimax(board_t* board, int depth, int alpha, int beta) {
    // If the game is over, return the score
    if (check_game_over(board))
        return (board->game_over == 1)? -INF : INF;
    // If the current depth is MAX, return the score
    if (depth == MAX_DEPTH) {
        int score = 0;
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (board->moves[i][j]) {
                    board->board[i][j] = board->player_turn;
                    score = make_move_minimax(board, depth + 1, alpha, beta);
                    board->board[i][j] = 0;
                    if (score > alpha) {
                        alpha = score;
                    }
                    if (alpha >= beta) {
                        return alpha;
                    }
                }
            }
        }
        return score;
    }
    // If the current depth is MIN, return the score
    else if (depth == 0) {
        int score = INF;
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (board->moves[i][j]) {
                    board->board[i][j] = board->player_turn;
                    score = make_move_minimax(board, depth - 1, alpha, beta);
                    board->board[i][j] = 0;
                    if (score < beta) {
                        beta = score;
                    }
                    if (alpha >= beta) {
                        return beta;
                    }
                }
            }
        }
        return score;
    }
    int best_score = INF;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board->moves[i][j]) {
                board->board[i][j] = board->player_turn;
                int score = make_move_minimax(board, depth - 1, alpha, beta);
                board->board[i][j] = 0;
                if (score > best_score) {
                    best_score = score;
                }
            }
        }
    }
    return best_score;
}

// Function to play the game
void play_game(board_t* board) {
    while (!check_game_over(board)) {
        print_board(board);
        printf("Enter row and column of move: ");
        scanf("%d %d", &board->player_turn, &board->player_turn);
        int row = board->player_turn / 100;
        int col = board->player_turn % 100;
        make_move(board, row, col);
    }
    printf("Game over!\n");
    print_board(board);
    if (board->game_over == 1)
        printf("It's a draw!\n");
    else if (board->game_over == 2)
        printf("Player 1 wins!\n");
}

int main() {
    board_t board;
    board.board[0][0] = 1;
    board.board[0][1] = 1;
    board.board[0][2] = 1;
    board.board[1][0] = 1;
    board.board[1][1] = 1;
    board.board[1][2] = 1;
    board.board[2][0] = 1;
    board.board[2][1] = 1;
    board.board[2][2] = 1;
    board.player_turn = 2;
    board.moves[0][0] = 1;
    board.moves[0][1] = 1;
    board.moves[0][2] = 1;
    board.moves[1][0] = 1;
    board.moves[1][1] = 1;
    board.moves[1][2] = 1;
    board.moves[2][0] = 1;
    board.moves[2][1] = 1;
    board.moves[2][2] = 1;
    board.game_over = 0;
    play_game(&board);
    return 0;
}