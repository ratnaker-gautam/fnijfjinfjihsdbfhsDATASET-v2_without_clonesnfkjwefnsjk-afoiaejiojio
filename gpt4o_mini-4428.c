//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8
#define EMPTY ' '
#define WHITE 'W'
#define BLACK 'B'

char board[SIZE][SIZE];

// Function prototypes
void initializeBoard();
void printBoard();
int makeMove(int x1, int y1, int x2, int y2, char player);
int isValidMove(int x1, int y1, int x2, int y2, char player);
void surrealistAction(char player);
void changeColors();

int main() {
    srand(time(NULL));
    initializeBoard();
    printBoard();

    char player = WHITE;
    int x1, y1, x2, y2;
    while (1) {
        if (player == WHITE) {
            printf("White's turn (X Y to move): ");
        } else {
            printf("Black's turn (X Y to move): ");
        }
        surrealistAction(player);
        scanf("%d %d", &x1, &y1);
        printf("Move to (X Y): ");
        scanf("%d %d", &x2, &y2);

        if (makeMove(x1, y1, x2, y2, player)) {
            printBoard();
            player = (player == WHITE) ? BLACK : WHITE;
            changeColors();
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
    
    return 0;
}

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = (i == 1) ? WHITE : (i == 6) ? BLACK : EMPTY;
        }
    }
}

void printBoard() {
    printf("\n");
    for (int i = SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[j][i]);
        }
        printf("\n");
    }
    printf("\n");
}

int makeMove(int x1, int y1, int x2, int y2, char player) {
    if (isValidMove(x1, y1, x2, y2, player)) {
        board[x2][y2] = board[x1][y1]; 
        board[x1][y1] = EMPTY;
        return 1;
    }
    return 0;
}

int isValidMove(int x1, int y1, int x2, int y2, char player) {
    if (x1 < 0 || x1 >= SIZE || y1 < 0 || y1 >= SIZE || 
        x2 < 0 || x2 >= SIZE || y2 < 0 || y2 >= SIZE) {
        return 0;
    }
    
    if (board[x1][y1] != player) {
        return 0; 
    }
    
    return 1; 
}

void surrealistAction(char player) {
    int fate = rand() % 5;
    switch (fate) {
        case 0: printf("The skies turn purple, and you imagine a unicorn... "); break;
        case 1: printf("A whisper of the stars tells you to move like water... "); break;
        case 2: printf("The chess pieces dance in whimsical patterns... "); break;
        case 3: printf("A flash of lightning illuminates your thoughts... "); break;
        case 4: printf("Time stops for a moment, and you ponder the infinite... "); break;
        default: break;
    }
}

void changeColors() {
    // Randomly adjust board colors in a surreal manner
    if (rand() % 2) {
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == WHITE) {
                    board[i][j] = 'C'; // Color change
                } else if (board[i][j] == BLACK) {
                    board[i][j] = 'O'; // Odd change
                }
            }
        }
        printf("Colors swirl and transform upon the chessboard.\n");
    }
}