//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

char board[3][3];

// Function prototypes
void initialize_board();
void print_board();
int is_moves_left();
int evaluate();
int minimax(int depth, int is_max);
int find_best_move();
void make_move(int row, int col, char player);
int check_winner();

int main() {
    int row, col, result;

    initialize_board();

    while (1) {
        print_board();
        
        // Player's turn
        printf("Enter row and column numbers (0-2) to place your 'X': ");
        scanf("%d %d", &row, &col);
        if (row < 0 || row > 2 || col < 0 || col > 2 || board[row][col] != EMPTY) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        make_move(row, col, PLAYER);
        result = check_winner();
        if (result != 0) {
            break;
        }

        // AI's turn
        if (is_moves_left()) {
            int best_move = find_best_move();
            row = best_move / 3;
            col = best_move % 3;
            make_move(row, col, AI);
            result = check_winner();
            if (result != 0) {
                break;
            }
        } else {
            break; // No more moves
        }
    }

    print_board();
    if (result == 1) {
        printf("Congratulations! You have won!\n");
    } else if (result == -1) {
        printf("AI has won! Better luck next time.\n");
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}

void initialize_board() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void print_board() {
    printf("\nBoard:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_moves_left() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                return 1;
            }
        }
    }
    return 0;
}

int evaluate() {
    // Check rows for a win
    for (int row = 0; row < 3; row++) {
        if (board[row][0] == board[row][1] && board[row][1] == board[row][2]) {
            if (board[row][0] == AI) {
                return +1; // AI wins
            }
            else if (board[row][0] == PLAYER) {
                return -1; // Player wins
            }
        }
    }
    // Check columns for a win
    for (int col = 0; col < 3; col++) {
        if (board[0][col] == board[1][col] && board[1][col] == board[2][col]) {
            if (board[0][col] == AI) {
                return +1; // AI wins
            }
            else if (board[0][col] == PLAYER) {
                return -1; // Player wins
            }
        }
    }
    
    // Check diagonals for a win
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        if (board[0][0] == AI) {
            return +1; // AI wins
        }
        else if (board[0][0] == PLAYER) {
            return -1; // Player wins
        }
    }
    
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        if (board[0][2] == AI) {
            return +1; // AI wins
        }
        else if (board[0][2] == PLAYER) {
            return -1; // Player wins
        }
    }
    
    return 0; // No winner yet
}

int minimax(int depth, int is_max) {
    int score = evaluate();

    // If AI has won
    if (score == 1) return score;

    // If Player has won
    if (score == -1) return score;

    // If no more moves left
    if (!is_moves_left()) return 0;

    if (is_max) {
        int best = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    best = (best > minimax(depth + 1, !is_max)) ? best : minimax(depth + 1, !is_max);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    best = (best < minimax(depth + 1, !is_max)) ? best : minimax(depth + 1, !is_max);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    }
}

int find_best_move() {
    int best_value = -1000;
    int best_move = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int move_value = minimax(0, 0);
                board[i][j] = EMPTY;

                if (move_value > best_value) {
                    best_move = i * 3 + j;
                    best_value = move_value;
                }
            }
        }
    }
    return best_move;
}

void make_move(int row, int col, char player) {
    board[row][col] = player;
}

int check_winner() {
    int result = evaluate();
    if (result != 0 || !is_moves_left()) {
        return result; // Player win, AI win or draw
    }
    return 0; // No result
}