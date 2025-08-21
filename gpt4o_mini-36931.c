//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 3

char board[SIZE][SIZE];
char player = 'X';
char ai = 'O';

// Function Prototypes
void initialize_board();
void display_board();
bool make_move(int x, int y, char mark);
bool is_winner(char mark);
bool is_board_full();
void ai_move();
int minimax(int depth, bool is_maximizing);
int get_best_move();

int main() {
    initialize_board();
    display_board();

    while (true) {
        // Player's move
        int x, y;
        printf("Enter your move (row and column): ");
        scanf("%d %d", &x, &y);
        
        if (!make_move(x - 1, y - 1, player)) {
            printf("Invalid move. Try again.\n");
            continue;
        }
        display_board();

        if (is_winner(player)) {
            printf("You have entered the void... You win!\n");
            break;
        }

        if (is_board_full()) {
            printf("The city is silent... It's a draw!\n");
            break;
        }

        // AI moves
        ai_move();
        display_board();

        if (is_winner(ai)) {
            printf("The rogue AI has taken control... You lose!\n");
            break;
        }

        if (is_board_full()) {
            printf("The city is silent... It's a draw!\n");
            break;
        }
    }

    return 0;
}

void initialize_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '-';
        }
    }
}

void display_board() {
    printf("Current Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

bool make_move(int x, int y, char mark) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE || board[x][y] != '-') {
        return false;
    }
    board[x][y] = mark;
    return true;
}

bool is_winner(char mark) {
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) ||
            (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark)) {
            return true;
        }
    }
    if ((board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) ||
        (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark)) {
        return true;
    }
    return false;
}

bool is_board_full() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == '-') {
                return false;
            }
        }
    }
    return true;
}

void ai_move() {
    int best_move = get_best_move();
    board[best_move / SIZE][best_move % SIZE] = ai;
    printf("AI moves: %d %d\n", best_move / SIZE + 1, best_move % SIZE + 1);
}

int minimax(int depth, bool is_maximizing) {
    if (is_winner(ai)) return 10 - depth;
    if (is_winner(player)) return depth - 10;
    if (is_board_full()) return 0;

    if (is_maximizing) {
        int best_score = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == '-') {
                    board[i][j] = ai;
                    int score = minimax(depth + 1, false);
                    board[i][j] = '-';
                    best_score = (score > best_score) ? score : best_score;
                }
            }
        }
        return best_score;
    } else {
        int best_score = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == '-') {
                    board[i][j] = player;
                    int score = minimax(depth + 1, true);
                    board[i][j] = '-';
                    best_score = (score < best_score) ? score : best_score;
                }
            }
        }
        return best_score;
    }
}

int get_best_move() {
    int best_score = -1000;
    int move = -1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == '-') {
                board[i][j] = ai;
                int score = minimax(0, false);
                board[i][j] = '-';
                if (score > best_score) {
                    best_score = score;
                    move = i * SIZE + j;
                }
            }
        }
    }
    return move;
}