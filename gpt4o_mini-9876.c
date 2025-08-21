//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

char board[SIZE][SIZE];

void initialize_board() {
    // Setting up the chessboard in its majestic glory
    const char* initial[SIZE] = {
        "rnbqkbnr", "pppppppp", "........", "........",
        "........", "........", "PPPPPPPP", "RNBQKBNR"
    };

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = initial[i][j];
        }
    }
}

void display_board() {
    // A tableau to showcase the elegance of the game
    printf("\n  A B C D E F G H\n");
    printf(" +----------------+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("|\n");
    }
    printf(" +----------------+\n");
}

int is_valid_move(int startX, int startY, int endX, int endY) {
    // A whimsical check to validate the move of pieces
    // This is a simplified function, no real chess logic is implemented
    if (startX < 0 || startX >= SIZE || startY < 0 || startY >= SIZE ||
        endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) {
        return 0;
    }
    char piece = board[startX][startY];
    char target = board[endX][endY];

    // Simply no moving to a square occupied by your own piece
    if ((piece >= 'a' && piece <= 'z' && target >= 'a' && target <= 'z') ||
        (piece >= 'A' && piece <= 'Z' && target >= 'A' && target <= 'Z')) {
        return 0;
    }
    return 1;
}

void make_move(int startX, int startY, int endX, int endY) {
    // An act of graceful transference of a piece
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = '.';
}

void random_ai_move() {
    // The AI, a whimsical spirit of chance!
    int startX, startY, endX, endY;
    do {
        startX = rand() % SIZE;
        startY = rand() % SIZE;
        endX = rand() % SIZE;
        endY = rand() % SIZE;
    } while (!is_valid_move(startX, startY, endX, endY) || board[startX][startY] == '.');

    printf("AI moves from (%d, %d) to (%d, %d)\n", 7 - startX, startY, 7 - endX, endY);
    make_move(startX, startY, endX, endY);
}

int main() {
    srand(time(NULL));
    initialize_board();
    display_board();

    while (1) {
        printf("Play your move (ex: e2 e4) or 'exit' to leave: ");
        
        char input[10];
        scanf("%s", input);
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Parse the player's move
        int startX = 8 - ((input[1] - '0')); // Row (0-7)
        int startY = input[0] - 'a'; // Column (0-7)
        int endX = 8 - ((input[4] - '0')); // Row (0-7)
        int endY = input[3] - 'a'; // Column (0-7)

        if (is_valid_move(startX, startY, endX, endY)) {
            make_move(startX, startY, endX, endY);
            display_board();
            random_ai_move();
            display_board();
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    printf("Thank you for playing!\n");
    return 0;
}