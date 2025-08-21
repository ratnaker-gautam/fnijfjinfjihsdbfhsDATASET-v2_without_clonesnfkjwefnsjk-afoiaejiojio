//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

// Cyberpunk-styled constants
#define GRID_SIZE 3
#define EMPTY_CELL "░░"
#define PLAYER_1 "▓▓"
#define PLAYER_2 "▒▒"

// AI difficulty levels
#define EASY 0
#define MEDIUM 1
#define HARD 2

// Game board
char grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the game board
void init_board() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY_CELL;
        }
    }
}

// Function to print the game board
void print_board() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%s ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a player has won
int check_win(char player) {
    // Check rows
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[i][0] == player && grid[i][1] == player && grid[i][2] == player) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[0][i] == player && grid[1][i] == player && grid[2][i] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (grid[0][0] == player && grid[1][1] == player && grid[2][2] == player) {
        return 1;
    }
    if (grid[0][2] == player && grid[1][1] == player && grid[2][0] == player) {
        return 1;
    }

    return 0;
}

// Function to get the AI's move
int get_ai_move(int difficulty) {
    int move;

    // Easy difficulty: Random move
    if (difficulty == EASY) {
        move = rand() % (GRID_SIZE * GRID_SIZE);
    }
    // Medium difficulty: Block player from winning
    else if (difficulty == MEDIUM) {
        // Check if player is about to win
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (grid[i][j] == EMPTY_CELL) {
                    grid[i][j] = PLAYER_2;
                    if (check_win(PLAYER_2)) {
                        move = i * GRID_SIZE + j;
                        grid[i][j] = EMPTY_CELL;
                        return move;
                    }
                    grid[i][j] = EMPTY_CELL;
                }
            }
        }
        // If player is not about to win, make a random move
        move = rand() % (GRID_SIZE * GRID_SIZE);
    }
    // Hard difficulty: Try to win
    else if (difficulty == HARD) {
        // Check if AI can win
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (grid[i][j] == EMPTY_CELL) {
                    grid[i][j] = PLAYER_2;
                    if (check_win(PLAYER_2)) {
                        move = i * GRID_SIZE + j;
                        grid[i][j] = EMPTY_CELL;
                        return move;
                    }
                    grid[i][j] = EMPTY_CELL;
                }
            }
        }
        // If AI cannot win, block player from winning
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (grid[i][j] == EMPTY_CELL) {
                    grid[i][j] = PLAYER_1;
                    if (check_win(PLAYER_1)) {
                        move = i * GRID_SIZE + j;
                        grid[i][j] = EMPTY_CELL;
                        return move;
                    }
                    grid[i][j] = EMPTY_CELL;
                }
            }
        }
        // If player cannot win, make a random move
        move = rand() % (GRID_SIZE * GRID_SIZE);
    }

    return move;
}

// Main game loop
int main() {
    // Initialize the game board
    init_board();

    // Get the AI's difficulty level
    int difficulty;
    printf("Enter AI difficulty level (0-2): ");
    scanf("%d", &difficulty);

    // Main game loop
    while (1) {
        // Print the game board
        print_board();

        // Get the player's move
        int player_move;
        printf("Enter your move (0-8): ");
        scanf("%d", &player_move);

        // Check if the player's move is valid
        if (player_move < 0 || player_move > GRID_SIZE * GRID_SIZE - 1 || grid[player_move / GRID_SIZE][player_move % GRID_SIZE] != EMPTY_CELL) {
            printf("Invalid move!\n");
            continue;
        }

        // Place the player's move on the board
        grid[player_move / GRID_SIZE][player_move % GRID_SIZE] = PLAYER_1;

        // Check if the player has won
        if (check_win(PLAYER_1)) {
            printf("You win!\n");
            break;
        }

        // Get the AI's move
        int ai_move = get_ai_move(difficulty);

        // Place the AI's move on the board
        grid[ai_move / GRID_SIZE][ai_move % GRID_SIZE] = PLAYER_2;

        // Check if the AI has won
        if (check_win(PLAYER_2)) {
            printf("AI wins!\n");
            break;
        }

        // Check if the game is a draw
        int draw = 1;
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (grid[i][j] == EMPTY_CELL) {
                    draw = 0;
                }
            }
        }
        if (draw) {
            printf("Draw!\n");
            break;
        }
    }

    return 0;
}