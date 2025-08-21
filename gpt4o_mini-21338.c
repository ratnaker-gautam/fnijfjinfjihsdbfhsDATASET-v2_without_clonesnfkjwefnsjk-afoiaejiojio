//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 8

// Enum for piece types
typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } Color;

// Struct for chess piece
typedef struct {
    PieceType type;
    Color color;
} Piece;

// Chess board
Piece board[SIZE][SIZE];

// Function prototypes
void initialize_board();
void display_board();
int is_valid_move(int sx, int sy, int dx, int dy);
void make_move(int sx, int sy, int dx, int dy);
void computer_move();
int get_random_move(int *sx, int *sy, int *dx, int *dy);

int main() {
    srand(time(NULL));
    initialize_board();
    display_board();

    while (1) {
        int sx, sy, dx, dy;
        printf("Enter move (ex: e2 e4): ");
        char move[10];
        fgets(move, sizeof(move), stdin);
        if (sscanf(move, "%c%d %c%d", &sx, &sy, &dx, &dy) != 4) {
            printf("Invalid input. Use format 'e2 e4'.\n");
            continue;
        }

        sx = sx - 'a'; // Convert 'a'-'h' to 0-7
        sy = 8 - sy;   // Convert '1'-'8' to 0-7
        dx = dx - 'a';
        dy = 8 - dy;

        if (is_valid_move(sx, sy, dx, dy)) {
            make_move(sx, sy, dx, dy);
            display_board();
            computer_move();
            display_board();
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    return 0;
}

void initialize_board() {
    // Initialize empty squares
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j].type = EMPTY;

    // Initialize pieces for white
    board[0][0] = (Piece){ROOK, WHITE};
    board[0][1] = (Piece){KNIGHT, WHITE};
    board[0][2] = (Piece){BISHOP, WHITE};
    board[0][3] = (Piece){QUEEN, WHITE};
    board[0][4] = (Piece){KING, WHITE};
    board[0][5] = (Piece){BISHOP, WHITE};
    board[0][6] = (Piece){KNIGHT, WHITE};
    board[0][7] = (Piece){ROOK, WHITE};
    for (int j = 0; j < SIZE; j++)
        board[1][j] = (Piece){PAWN, WHITE};

    // Initialize pieces for black
    board[7][0] = (Piece){ROOK, BLACK};
    board[7][1] = (Piece){KNIGHT, BLACK};
    board[7][2] = (Piece){BISHOP, BLACK};
    board[7][3] = (Piece){QUEEN, BLACK};
    board[7][4] = (Piece){KING, BLACK};
    board[7][5] = (Piece){BISHOP, BLACK};
    board[7][6] = (Piece){KNIGHT, BLACK};
    board[7][7] = (Piece){ROOK, BLACK};
    for (int j = 0; j < SIZE; j++)
        board[6][j] = (Piece){PAWN, BLACK};
}

void display_board() {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            switch (board[i][j].type) {
                case PAWN:   printf("P "); break;
                case ROOK:   printf("R "); break;
                case KNIGHT: printf("N "); break;
                case BISHOP: printf("B "); break;
                case QUEEN:  printf("Q "); break;
                case KING:   printf("K "); break;
                default:     printf(". "); break;
            }
        }
        printf("\n");
    }
}

int is_valid_move(int sx, int sy, int dx, int dy) {
    // Simplified validation: check if destination is within bounds and not occupied by same color
    if (dx < 0 || dx >= SIZE || dy < 0 || dy >= SIZE) return 0;
    if (board[sx][sy].type == EMPTY) return 0;
    if (board[dx][dy].type != EMPTY && board[dx][dy].color == board[sx][sy].color) return 0;

    // Basic move validation for pawns as an example
    Piece piece = board[sx][sy];
    if (piece.type == PAWN) {
        if (piece.color == WHITE && sy == 1 && dy == sy + 2 && dx == sx) return 1; // Double move
        if (piece.color == WHITE && dy == sy + 1 && (dx == sx || dx == sx + 1 || dx == sx - 1)) return 1; // Single move
        if (piece.color == BLACK && sy == 6 && dy == sy - 2 && dx == sx) return 1; // Double move
        if (piece.color == BLACK && dy == sy - 1 && (dx == sx || dx == sx + 1 || dx == sx - 1)) return 1; // Single move
    }
    
    return 0; // Other pieces' movements not implemented
}

void make_move(int sx, int sy, int dx, int dy) {
    board[dx][dy] = board[sx][sy];
    board[sx][sy].type = EMPTY;
}

void computer_move() {
    int sx, sy, dx, dy;
    if (get_random_move(&sx, &sy, &dx, &dy)) {
        make_move(sx, sy, dx, dy);
        printf("Computer moved from %c%d to %c%d\n", 'a' + sx, 8 - sy, 'a' + dx, 8 - dy);
    }
}

int get_random_move(int *sx, int *sy, int *dx, int *dy) {
    int move_found = 0;
    while (!move_found) {
        *sx = rand() % SIZE;
        *sy = rand() % SIZE;
        *dx = rand() % SIZE;
        *dy = rand() % SIZE;
        
        if (is_valid_move(*sx, *sy, *dx, *dy)) {
            move_found = 1;
        }
    }
    return 1;
}