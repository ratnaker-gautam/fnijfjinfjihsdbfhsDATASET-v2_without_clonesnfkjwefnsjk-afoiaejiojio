//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char player_turn;
} ChessGame;

void initialize_board(ChessGame *game);
void print_board(const ChessGame *game);
int move_piece(ChessGame *game, const char *move);
int is_valid_move(const ChessGame *game, const char *move);
void swap_positions(char *a, char *b);
void save_game(const ChessGame *game, const char *filename);
void load_game(ChessGame *game, const char *filename);
void switch_turn(ChessGame *game);

int main() {
    ChessGame game;
    initialize_board(&game);
    char command[100];

    printf("Welcome to the C Chess Engine!\n");
    while (1) {
        print_board(&game);
        printf("Enter your move (or 'save <filename>' to save, 'load <filename>' to load, 'exit' to quit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the game. Goodbye!\n");
            break;
        } else if (strncmp(command, "save", 4) == 0) {
            char filename[100];
            sscanf(command + 5, "%s", filename);
            save_game(&game, filename);
            printf("Game saved to %s\n", filename);
        } else if (strncmp(command, "load", 4) == 0) {
            char filename[100];
            sscanf(command + 5, "%s", filename);
            load_game(&game, filename);
            printf("Game loaded from %s\n", filename);
        } else {
            if (move_piece(&game, command)) {
                switch_turn(&game);
            } else {
                printf("Invalid move. Try again.\n");
            }
        }
    }
    return 0;
}

void initialize_board(ChessGame *game) {
    char initial_board[BOARD_SIZE][BOARD_SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    memcpy(game->board, initial_board, sizeof(initial_board));
    game->player_turn = 'w'; // White starts first
}

void print_board(const ChessGame *game) {
    printf("\nCurrent board:\n");
    for (int row = BOARD_SIZE - 1; row >= 0; row--) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf("%c ", game->board[row][col]);
        }
        printf("\n");
    }
    printf("Turn: %s\n", game->player_turn == 'w' ? "White" : "Black");
}

int move_piece(ChessGame *game, const char *move) {
    int from_x, from_y, to_x, to_y;
    if (sscanf(move, "%d%d-%d%d", &from_x, &from_y, &to_x, &to_y) != 4) {
        return 0; // Invalid format
    }
    from_x--; from_y--; to_x--; to_y--; // Adjust to 0-indexed

    if (is_valid_move(game, move)) {
        swap_positions(&game->board[to_y][to_x], &game->board[from_y][from_x]);
        game->board[from_y][from_x] = ' ';
        return 1;
    }
    return 0;
}

int is_valid_move(const ChessGame *game, const char *move) {
    // For simplification purposes, we're not implementing all rules
    // Placeholder for more complete move validation
    return 1; // Assume every move is valid for this demo
}

void swap_positions(char *a, char *b) {
    char temp = *a;
    *a = *b;
    *b = temp;
}

void save_game(const ChessGame *game, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file) {
        fwrite(game->board, sizeof(game->board), 1, file);
        fputc(game->player_turn, file);
        fclose(file);
    }
}

void load_game(ChessGame *game, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) {
        fread(game->board, sizeof(game->board), 1, file);
        game->player_turn = fgetc(file);
        fclose(file);
    }
}

void switch_turn(ChessGame *game) {
    game->player_turn = (game->player_turn == 'w') ? 'b' : 'w';
}