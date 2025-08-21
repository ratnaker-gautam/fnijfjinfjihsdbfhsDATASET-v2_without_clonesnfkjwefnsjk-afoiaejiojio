//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Table game constants
#define TABLE_SIZE 8
#define NUM_PLAYERS 2

// Player types
enum player_type {
    HUMAN,
    COMPUTER
};

// Game states
enum game_state {
    IN_PROGRESS,
    PLAYER_1_WINS,
    PLAYER_2_WINS,
    DRAW
};

// Table game board
char table[TABLE_SIZE][TABLE_SIZE];

// Function prototypes
void initialize_table();
void print_table();
int get_player_move(enum player_type player);
int make_move(int row, int col, enum player_type player);
enum game_state check_game_state();

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the table
    initialize_table();

    // Print the table
    print_table();

    // Game loop
    enum game_state state = IN_PROGRESS;
    while (state == IN_PROGRESS) {
        // Get player 1's move
        int player1_row = get_player_move(HUMAN);
        int player1_col = get_player_move(HUMAN);

        // Make player 1's move
        if (make_move(player1_row, player1_col, HUMAN) == 0) {
            // Player 1's move was invalid
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Print the table
        print_table();

        // Check the game state
        state = check_game_state();

        // If the game is over, print the result
        if (state != IN_PROGRESS) {
            switch (state) {
            case PLAYER_1_WINS:
                printf("Player 1 wins!\n");
                break;
            case PLAYER_2_WINS:
                printf("Player 2 wins!\n");
                break;
            case DRAW:
                printf("Draw!\n");
                break;
            }
        }
    }

    return 0;
}

void initialize_table() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        for (int j = 0; j < TABLE_SIZE; j++) {
            table[i][j] = ' ';
        }
    }
}

void print_table() {
    printf("  ");
    for (int i = 0; i < TABLE_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < TABLE_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < TABLE_SIZE; j++) {
            printf("%c ", table[i][j]);
        }
        printf("\n");
    }
}

int get_player_move(enum player_type player) {
    int move;
    if (player == HUMAN) {
        printf("Player %d, enter your move (row, column): ", player + 1);
        scanf(" %d, %d", &move, &move);
    } else {
        // Computer player makes a random move
        move = rand() % TABLE_SIZE;
    }
    return move;
}

int make_move(int row, int col, enum player_type player) {
    if (row < 0 || row >= TABLE_SIZE || col < 0 || col >= TABLE_SIZE) {
        return 0; // Invalid move
    }

    if (table[row][col] != ' ') {
        return 0; // Cell is already occupied
    }

    table[row][col] = (player == HUMAN) ? 'X' : 'O';
    return 1; // Valid move
}

enum game_state check_game_state() {
    // Check for a win in each row
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i][0] != ' ' && table[i][0] == table[i][1] && table[i][1] == table[i][2]) {
            return (table[i][0] == 'X') ? PLAYER_1_WINS : PLAYER_2_WINS;
        }
    }

    // Check for a win in each column
    for (int j = 0; j < TABLE_SIZE; j++) {
        if (table[0][j] != ' ' && table[0][j] == table[1][j] && table[1][j] == table[2][j]) {
            return (table[0][j] == 'X') ? PLAYER_1_WINS : PLAYER_2_WINS;
        }
    }

    // Check for a win in each diagonal
    if (table[0][0] != ' ' && table[0][0] == table[1][1] && table[1][1] == table[2][2]) {
        return (table[0][0] == 'X') ? PLAYER_1_WINS : PLAYER_2_WINS;
    }
    if (table[0][2] != ' ' && table[0][2] == table[1][1] && table[1][1] == table[2][0]) {
        return (table[0][2] == 'X') ? PLAYER_1_WINS : PLAYER_2_WINS;
    }

    // Check for a draw
    int num_empty_cells = 0;
    for (int i = 0; i < TABLE_SIZE; i++) {
        for (int j = 0; j < TABLE_SIZE; j++) {
            if (table[i][j] == ' ') {
                num_empty_cells++;
            }
        }
    }
    if (num_empty_cells == 0) {
        return DRAW;
    }

    // No winner yet
    return IN_PROGRESS;
}