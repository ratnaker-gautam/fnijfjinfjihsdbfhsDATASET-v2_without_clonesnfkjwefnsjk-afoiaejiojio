//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define W 8
#define H 8
#define P 16

typedef struct {
    char board[H][W];
    char turn;
} ChessGame;

void initialize(ChessGame *game) {
    const char *rows[8] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    
    for (int i = 0; i < H; i++)
        strncpy(game->board[i], rows[i], W);
    
    game->turn = 'w'; // White starts first
}

void print_board(const ChessGame *game) {
    printf("\n  a b c d e f g h\n");
    for (int y = 0; y < H; y++) {
        printf("%d ", 8 - y);
        for (int x = 0; x < W; x++) {
            printf("%c ", game->board[y][x]);
        }
        printf("\n");
    }
}

int evaluate_position(const ChessGame *game) {
    int score = 0;
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            char piece = game->board[y][x];
            if (islower(piece)) score -= piece - 'a' + 1; // Lowercase is black
            else if (isupper(piece)) score += piece - 'A' + 1; // Uppercase is white
        }
    }
    return score;
}

int valid_move(const ChessGame *game, const char *move) {
    // Simplified move validation for example purposes
    return strlen(move) == 4 && isalpha(move[0]) && isdigit(move[1]) && 
           isalpha(move[2]) && isdigit(move[3]);
}

void make_move(ChessGame *game, const char *move) {
    int src_x = move[0] - 'a';
    int src_y = 8 - (move[1] - '0');
    int dst_x = move[2] - 'a';
    int dst_y = 8 - (move[3] - '0');

    game->board[dst_y][dst_x] = game->board[src_y][src_x];
    game->board[src_y][src_x] = '.';

    game->turn = (game->turn == 'w') ? 'b' : 'w'; // Switch turn
}

void simple_ai(ChessGame *game) {
    // Simple AI: Make random valid move
    for (int i = 0; i < 1000; i++) {
        int src_x = rand() % W;
        int src_y = rand() % H;
        int dst_x = rand() % W;
        int dst_y = rand() % H;

        char move[5];
        sprintf(move, "%c%d%c%d", 'a' + src_x, 8 - src_y, 'a' + dst_x, 8 - dst_y);
        
        if (valid_move(game, move)) {
            printf("AI chose move: %s\n", move);
            make_move(game, move);
            break;
        }
    }
}

int main() {
    ChessGame game;
    initialize(&game);
    print_board(&game);

    while (1) {
        printf("\nYour move (e.g. e2e4): ");
        char move[5];
        scanf("%4s", move);

        if (valid_move(&game, move)) {
            make_move(&game, move);
            print_board(&game);
            printf("Evaluation score: %d\n", evaluate_position(&game));

            printf("AI's turn...\n");
            simple_ai(&game);
            print_board(&game);
            printf("Evaluation score: %d\n", evaluate_position(&game));
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
    return 0;
}