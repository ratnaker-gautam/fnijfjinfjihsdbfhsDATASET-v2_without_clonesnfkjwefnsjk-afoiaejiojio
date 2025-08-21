//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8
#define MAX_DEPTH 3

char board[BOARD_SIZE][BOARD_SIZE];

void init_board() {
    const char *initial_setup = 
        "rnbqkbnr"
        "pppppppp"
        "........"
        "........"
        "........"
        "........"
        "PPPPPPPP"
        "RNBQKBNR";
    
    for(int i = 0; i < BOARD_SIZE; i++) {
        for(int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = initial_setup[i * BOARD_SIZE + j];
        }
    }
}

void print_board() {
    for(int i = 0; i < BOARD_SIZE; i++) {
        for(int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

bool is_valid_move(int startX, int startY, int endX, int endY) {
    return (startX >= 0 && startX < BOARD_SIZE && startY >= 0 && startY < BOARD_SIZE &&
            endX >= 0 && endX < BOARD_SIZE && endY >= 0 && endY < BOARD_SIZE &&
            (board[endX][endY] == '.' || 
             (startY == endY && board[startX][startY] >= 'A' && board[endX][endY] <= 'Z') ||
             (startY == endY && board[startX][startY] <= 'Z' && board[endX][endY] >= 'a')));
}

void make_move(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = '.';
}

int evaluate_board() {
    int score = 0;
    for(int i = 0; i < BOARD_SIZE; i++) {
        for(int j = 0; j < BOARD_SIZE; j++) {
            if(board[i][j] != '.') {
                score += (board[i][j] >= 'A' && board[i][j] <= 'Z') ? 1 : -1;
            }
        }
    }
    return score;
}

int minimax(int depth, bool isMaximizing) {
    if(depth == 0) {
        return evaluate_board();
    }

    if(isMaximizing) {
        int best_value = -10000;
        for(int i = 0; i < BOARD_SIZE; i++) {
            for(int j = 0; j < BOARD_SIZE; j++) {
                if(board[i][j] >= 'A' && board[i][j] <= 'Z') {
                    for(int x = 0; x < BOARD_SIZE; x++) {
                        for(int y = 0; y < BOARD_SIZE; y++) {
                            if(is_valid_move(i, j, x, y)) {
                                char original = board[x][y];
                                make_move(i, j, x, y);
                                int move_value = minimax(depth - 1, false);
                                board[x][y] = original;
                                board[i][j] = board[x][y];
                                if(move_value > best_value) {
                                    best_value = move_value;
                                }
                            }
                        }
                    }
                }
            }
        }
        return best_value;
    } else {
        int best_value = 10000;
        for(int i = 0; i < BOARD_SIZE; i++) {
            for(int j = 0; j < BOARD_SIZE; j++) {
                if(board[i][j] <= 'z' && board[i][j] >= 'a') {
                    for(int x = 0; x < BOARD_SIZE; x++) {
                        for(int y = 0; y < BOARD_SIZE; y++) {
                            if(is_valid_move(i, j, x, y)) {
                                char original = board[x][y];
                                make_move(i, j, x, y);
                                int move_value = minimax(depth - 1, true);
                                board[x][y] = original;
                                board[i][j] = board[x][y];
                                if(move_value < best_value) {
                                    best_value = move_value;
                                }
                            }
                        }
                    }
                }
            }
        }
        return best_value;
    }
}

void ai_move() {
    int best_value = -10000;
    int best_x = -1, best_y = -1, best_target_x = -1, best_target_y = -1;

    for(int i = 0; i < BOARD_SIZE; i++) {
        for(int j = 0; j < BOARD_SIZE; j++) {
            if(board[i][j] >= 'A' && board[i][j] <= 'Z') {
                for(int x = 0; x < BOARD_SIZE; x++) {
                    for(int y = 0; y < BOARD_SIZE; y++) {
                        if(is_valid_move(i, j, x, y)) {
                            char original = board[x][y];
                            make_move(i, j, x, y);
                            int move_value = minimax(MAX_DEPTH - 1, false);
                            board[x][y] = original;
                            board[i][j] = board[x][y];
                            if(move_value > best_value) {
                                best_value = move_value;
                                best_x = i;
                                best_y = j;
                                best_target_x = x;
                                best_target_y = y;
                            }
                        }
                    }
                }
            }
        }
    }

    if(best_x != -1) {
        make_move(best_x, best_y, best_target_x, best_target_y);
    }
}

void play_game() {
    printf("Welcome to Chess! You are playing as black. Use coordinates (e.g., e2 e4) to make a move.\n");
    
    while(true) {
        print_board();
        char user_input[10];
        printf("Your move: ");
        fgets(user_input, sizeof(user_input), stdin);

        int start_x = user_input[1] - '1';
        int start_y = user_input[0] - 'a';
        int end_x = user_input[4] - '1';
        int end_y = user_input[3] - 'a';

        if(is_valid_move(start_x, start_y, end_x, end_y)) {
            make_move(start_x, start_y, end_x, end_y);
            ai_move();
        } else {
            printf("Invalid move! Please try again.\n");
        }
    }
}

int main() {
    init_board();
    play_game();
    return 0;
}