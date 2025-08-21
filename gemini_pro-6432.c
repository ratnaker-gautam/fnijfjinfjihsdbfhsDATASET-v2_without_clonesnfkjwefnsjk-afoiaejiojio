//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

// Data structures
struct Table {
    char board[BOARD_SIZE][BOARD_SIZE];
    int num_balls;
    int num_holes;
};

struct Player {
    char name[20];
    int score;
    int num_turns;
};

// Function prototypes
void init_table(struct Table *table);
void print_table(struct Table *table);
bool is_valid_move(struct Table *table, int row, int col);
void make_move(struct Table *table, int row, int col);
int count_balls(struct Table *table);
int count_holes(struct Table *table);
void init_player(struct Player *player);
void print_player(struct Player *player);
void play_game(struct Table *table, struct Player *players, int num_players);

// Main function
int main() {
    // Initialize the table
    struct Table table;
    init_table(&table);

    // Initialize the players
    struct Player players[2];
    for (int i = 0; i < 2; i++) {
        init_player(&players[i]);
    }

    // Play the game
    play_game(&table, players, 2);

    return 0;
}

// Function definitions
void init_table(struct Table *table) {
    // Set the board to be empty
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            table->board[i][j] = ' ';
        }
    }

    // Place the balls on the board
    for (int i = 0; i < 16; i++) {
        int row = rand() % BOARD_SIZE;
        int col = rand() % BOARD_SIZE;
        table->board[row][col] = 'O';
    }

    // Place the holes on the board
    for (int i = 0; i < 4; i++) {
        int row = rand() % BOARD_SIZE;
        int col = rand() % BOARD_SIZE;
        table->board[row][col] = 'X';
    }

    // Set the number of balls and holes
    table->num_balls = 16;
    table->num_holes = 4;
}

void print_table(struct Table *table) {
    // Print the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", table->board[i][j]);
        }
        printf("\n");
    }
}

bool is_valid_move(struct Table *table, int row, int col) {
    // Check if the move is within the bounds of the board
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return false;
    }

    // Check if the move is on an empty space
    if (table->board[row][col] != ' ') {
        return false;
    }

    return true;
}

void make_move(struct Table *table, int row, int col) {
    // Place a ball on the board
    table->board[row][col] = 'O';

    // Increment the number of balls
    table->num_balls++;
}

int count_balls(struct Table *table) {
    // Count the number of balls on the board
    int num_balls = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (table->board[i][j] == 'O') {
                num_balls++;
            }
        }
    }

    return num_balls;
}

int count_holes(struct Table *table) {
    // Count the number of holes on the board
    int num_holes = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (table->board[i][j] == 'X') {
                num_holes++;
            }
        }
    }

    return num_holes;
}

void init_player(struct Player *player) {
    // Set the player's name to be empty
    player->name[0] = '\0';

    // Set the player's score to be 0
    player->score = 0;

    // Set the player's number of turns to be 0
    player->num_turns = 0;
}

void print_player(struct Player *player) {
    // Print the player's name
    printf("%s\n", player->name);

    // Print the player's score
    printf("Score: %d\n", player->score);

    // Print the player's number of turns
    printf("Turns: %d\n", player->num_turns);
}

void play_game(struct Table *table, struct Player *players, int num_players) {
    // Initialize the game state
    bool game_over = false;
    int current_player = 0;

    // Loop until the game is over
    while (!game_over) {
        // Get the player's move
        int row, col;
        printf("%s's turn:\n", players[current_player].name);
        printf("Enter row: ");
        scanf("%d", &row);
        printf("Enter column: ");
        scanf("%d", &col);

        // Check if the move is valid
        if (!is_valid_move(table, row, col)) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // Make the move
        make_move(table, row, col);

        // Check if the game is over
        if (count_balls(table) == 0 || count_holes(table) == 0) {
            game_over = true;
        }

        // Switch to the next player
        current_player = (current_player + 1) % num_players;
    }

    // Print the final score
    for (int i = 0; i < num_players; i++) {
        print_player(&players[i]);
    }
}