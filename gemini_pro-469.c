//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY ' '

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char next_player;
    int best_score;
    int best_move_x;
    int best_move_y;
} game_state;

int evaluate(game_state *state) {
    // Check for a win
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (state->board[i][0] != EMPTY && state->board[i][0] == state->board[i][1] && state->board[i][1] == state->board[i][2]) {
            if (state->board[i][0] == PLAYER_X) {
                return 10;
            } else if (state->board[i][0] == PLAYER_O) {
                return -10;
            }
        }
        if (state->board[0][i] != EMPTY && state->board[0][i] == state->board[1][i] && state->board[1][i] == state->board[2][i]) {
            if (state->board[0][i] == PLAYER_X) {
                return 10;
            } else if (state->board[0][i] == PLAYER_O) {
                return -10;
            }
        }
    }
    if (state->board[0][0] != EMPTY && state->board[0][0] == state->board[1][1] && state->board[1][1] == state->board[2][2]) {
        if (state->board[0][0] == PLAYER_X) {
            return 10;
        } else if (state->board[0][0] == PLAYER_O) {
            return -10;
        }
    }
    if (state->board[0][2] != EMPTY && state->board[0][2] == state->board[1][1] && state->board[1][1] == state->board[2][0]) {
        if (state->board[0][2] == PLAYER_X) {
            return 10;
        } else if (state->board[0][2] == PLAYER_O) {
            return -10;
        }
    }

    // Check for a tie
    int tie = 1;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (state->board[i][j] == EMPTY) {
                tie = 0;
                break;
            }
        }
    }
    if (tie) {
        return 0;
    }

    // Recursively evaluate all possible moves
    int best_score = -10000;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (state->board[i][j] == EMPTY) {
                game_state new_state = *state;
                new_state.board[i][j] = state->next_player;
                new_state.next_player = (state->next_player == PLAYER_X) ? PLAYER_O : PLAYER_X;
                int score = -evaluate(&new_state);
                if (score > best_score) {
                    best_score = score;
                    state->best_move_x = i;
                    state->best_move_y = j;
                }
            }
        }
    }

    return best_score;
}

void print_board(game_state *state) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", state->board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    game_state state;

    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            state.board[i][j] = EMPTY;
        }
    }

    // Set the starting player
    state.next_player = PLAYER_X;

    // Print the initial board
    print_board(&state);

    // Play the game
    while (1) {
        // Get the player's move
        int x, y;
        printf("Enter your move (row, column): ");
        scanf("%d %d", &x, &y);

        // Check if the move is valid
        if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE || state.board[x][y] != EMPTY) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // Make the move
        state.board[x][y] = state.next_player;

        // Print the board
        print_board(&state);

        // Check if the game is over
        int score = evaluate(&state);
        if (score == 10) {
            printf("You win!\n");
            break;
        } else if (score == -10) {
            printf("You lose!\n");
            break;
        } else if (score == 0) {
            printf("Tie!\n");
            break;
        }

        // Get the AI's move
        evaluate(&state);
        state.board[state.best_move_x][state.best_move_y] = state.next_player;

        // Print the board
        print_board(&state);

        // Check if the game is over
        score = evaluate(&state);
        if (score == 10) {
            printf("You win!\n");
            break;
        } else if (score == -10) {
            printf("You lose!\n");
            break;
        } else if (score == 0) {
            printf("Tie!\n");
            break;
        }

        // Switch the player
        state.next_player = (state.next_player == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    return 0;
}