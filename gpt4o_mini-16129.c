//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: accurate
#include <stdio.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

void print_board(char board[3][3]);
int check_winner(char board[3][3]);
void make_move(char board[3][3], int row, int col, char player);
int is_moves_left(char board[3][3]);
int minimax(char board[3][3], int depth, int is_ai);
void best_move(char board[3][3], int *best_row, int *best_col);

int main() {
    char board[3][3] = {
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY}
    };
    
    int row, col, winner;

    while (1) {
        print_board(board);
        
        // Player move
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        row--;
        col--;
        
        if (row < 0 || row > 2 || col < 0 || col > 2 || board[row][col] != EMPTY) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        make_move(board, row, col, PLAYER);
        
        winner = check_winner(board);
        if (winner) {
            print_board(board);
            printf("Player wins!\n");
            break;
        }
        
        if (!is_moves_left(board)) {
            print_board(board);
            printf("It's a draw!\n");
            break;
        }

        // AI move
        int best_row, best_col;
        best_move(board, &best_row, &best_col);
        make_move(board, best_row, best_col, AI);

        winner = check_winner(board);
        if (winner) {
            print_board(board);
            printf("AI wins!\n");
            break;
        }

        if (!is_moves_left(board)) {
            print_board(board);
            printf("It's a draw!\n");
            break;
        }
    }
    
    return 0;
}

void print_board(char board[3][3]) {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf(" %c ", board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) printf("---|---|---\n");
    }
    printf("\n");
}

int check_winner(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];
        if (board[0][i] != EMPTY && board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return board[0][i];
    }
    if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];
    if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];
    
    return 0;
}

void make_move(char board[3][3], int row, int col, char player) {
    board[row][col] = player;
}

int is_moves_left(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY)
                return 1;
        }
    }
    return 0;
}

int minimax(char board[3][3], int depth, int is_ai) {
    int score = check_winner(board);
    
    if (score == AI)
        return 10 - depth;
    if (score == PLAYER)
        return depth - 10;
    
    if (!is_moves_left(board))
        return 0;

    if (is_ai) {
        int best = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    best = (best > minimax(board, depth + 1, !is_ai)) ? best : minimax(board, depth + 1, !is_ai);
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
                    best = (best < minimax(board, depth + 1, !is_ai)) ? best : minimax(board, depth + 1, !is_ai);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    }
}

void best_move(char board[3][3], int *best_row, int *best_col) {
    int best_value = -1000;
    *best_row = -1;
    *best_col = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int move_value = minimax(board, 0, 0);
                board[i][j] = EMPTY;
                if (move_value > best_value) {
                    *best_row = i;
                    *best_col = j;
                    best_value = move_value;
                }
            }
        }
    }
}