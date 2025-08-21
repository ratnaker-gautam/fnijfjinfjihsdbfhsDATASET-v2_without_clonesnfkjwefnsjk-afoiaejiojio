//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BOARD_SIZE 4
#define NUM_PAIRS (BOARD_SIZE * BOARD_SIZE) / 2

typedef struct {
    int x;
    int y;
} pos_t;

typedef struct {
    bool revealed;
    int value;
} cell_t;

cell_t board[BOARD_SIZE][BOARD_SIZE];
int pairs_found;
bool game_over;

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].revealed) {
                printf("%d ", board[i][j].value);
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

pos_t get_pos() {
    int row, col;
    printf("Enter row and column (0-3): ");
    scanf("%d %d", &row, &col);
    while (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        printf("Invalid input. Enter row and column (0-3): ");
        scanf("%d %d", &row, &col);
    }
    return (pos_t) {row, col};
}

bool reveal_cell(pos_t pos) {
    if (board[pos.x][pos.y].revealed) {
        return true; // Already revealed
    }
    board[pos.x][pos.y].revealed = true;
    return board[pos.x][pos.y].value == 0; // Found a blank cell
}

bool check_match(pos_t pos1, pos_t pos2) {
    return board[pos1.x][pos1.y].value == board[pos2.x][pos2.y].value;
}

bool match_found(pos_t pos1, pos_t pos2) {
    if (check_match(pos1, pos2)) {
        if (++pairs_found == NUM_PAIRS) {
            game_over = true;
        }
        return true; // Match found
    }
    return false; // No match
}

bool game_loop(pos_t prev_pos) {
    if (game_over) {
        return false; // Game over
    }
    pos_t pos1 = get_pos();
    if (reveal_cell(pos1)) {
        print_board();
        return game_loop(prev_pos); // Already revealed, try again
    }
    if (prev_pos.x != -1) { // Not first move
        if (match_found(pos1, prev_pos)) {
            printf("Match found!\n");
        } else {
            print_board();
            printf("No match. Try again.\n");
        }
    }
    return game_loop(pos1); // Recursively call game loop
}

void init_board() {
    int values[NUM_PAIRS];
    for (int i = 0; i < NUM_PAIRS; i++) {
        values[i] = i + 1;
    }
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            int rand_idx = rand() % (NUM_PAIRS - i);
            board[i][j].revealed = false;
            board[i][j].value = values[rand_idx];
            values[rand_idx] = values[NUM_PAIRS - i - 1];
        }
    }
}

int main() {
    init_board();
    game_over = false;
    pairs_found = 0;
    game_loop((pos_t) {-1, -1});
    if (game_over) {
        printf("Congratulations! You found all the pairs.\n");
    } else {
        printf("Game over. You didn't find all the pairs.\n");
    }
    return 0;
}