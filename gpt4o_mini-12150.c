//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
} ChessBoard;

void initialize_board(ChessBoard* chessBoard);
void print_board(const ChessBoard* chessBoard);
int is_valid_move(const ChessBoard* chessBoard, int startX, int startY, int endX, int endY);
void make_move(ChessBoard* chessBoard, int startX, int startY, int endX, int endY);
void player_move(ChessBoard* chessBoard);
void ai_move(ChessBoard* chessBoard);
void get_random_move(const ChessBoard* chessBoard, int* startX, int* startY, int* endX, int* endY);
int is_in_bounds(int x, int y);
int is_empty(const ChessBoard* chessBoard, int x, int y);

int main() {
    ChessBoard chessBoard;
    initialize_board(&chessBoard);
    
    while(1) {
        print_board(&chessBoard);
        player_move(&chessBoard);
        print_board(&chessBoard);
        ai_move(&chessBoard);
    }
    return 0;
}

void initialize_board(ChessBoard* chessBoard) {
    const char* initial_setup[SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            chessBoard->board[i][j] = initial_setup[i][j];
        }
    }
}

void print_board(const ChessBoard* chessBoard) {
    printf("\n");
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", chessBoard->board[i][j]);
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

int is_valid_move(const ChessBoard* chessBoard, int startX, int startY, int endX, int endY) {
    if (!is_in_bounds(startX, startY) || !is_in_bounds(endX, endY)) return 0;
    char piece = chessBoard->board[startX][startY];
    // Simple validation: Make sure the destination is either empty or contains an opponent's piece
    return is_empty(chessBoard, endX, endY) || (piece >= 'a' && chessBoard->board[endX][endY] >= 'a');
}

void make_move(ChessBoard* chessBoard, int startX, int startY, int endX, int endY) {
    chessBoard->board[endX][endY] = chessBoard->board[startX][startY];
    chessBoard->board[startX][startY] = '.';
}

void player_move(ChessBoard* chessBoard) {
    char start_col, end_col;
    int start_row, end_row;
    printf("Enter your move (e.g., 'e2 e4'): ");
    scanf(" %c%d %c%d", &start_col, &start_row, &end_col, &end_row);
    
    int startX = start_row - 1;
    int startY = start_col - 'a';
    int endX = end_row - 1;
    int endY = end_col - 'a';
    
    if (is_valid_move(chessBoard, startX, startY, endX, endY)) {
        make_move(chessBoard, startX, startY, endX, endY);
    } else {
        printf("Invalid move. Try again.\n");
        player_move(chessBoard);
    }
}

void ai_move(ChessBoard* chessBoard) {
    int startX, startY, endX, endY;
    get_random_move(chessBoard, &startX, &startY, &endX, &endY);
    
    printf("AI moves from %c%d to %c%d\n", startY + 'a', startX + 1, endY + 'a', endX + 1);
    make_move(chessBoard, startX, startY, endX, endY);
}

void get_random_move(const ChessBoard* chessBoard, int* startX, int* startY, int* endX, int* endY) {
    srand(time(NULL));
    do {
        *startX = rand() % SIZE;
        *startY = rand() % SIZE;
        *endX = rand() % SIZE;
        *endY = rand() % SIZE;
    } while (!is_valid_move(chessBoard, *startX, *startY, *endX, *endY));
}

int is_in_bounds(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

int is_empty(const ChessBoard* chessBoard, int x, int y) {
    return chessBoard->board[x][y] == '.';
}