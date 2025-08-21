//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define GRID_SIZE 4
#define NUM_PAIRS (GRID_SIZE * GRID_SIZE) / 2
#define MAX_TRIES 10

typedef struct {
    char symbol;
    int revealed;
} Card;

void initializeBoard(Card board[GRID_SIZE][GRID_SIZE]) {
    char symbols[NUM_PAIRS] = {
        'A', 'A', 'B', 'B', 'C', 'C', 'D', 'D',
        'E', 'E', 'F', 'F', 'G', 'G', 'H', 'H'
    };
    int indices[NUM_PAIRS * 2];
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        indices[i] = i;
    }
    
    srand(time(NULL));
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        int j = rand() % (NUM_PAIRS * 2);
        int temp = indices[i];
        indices[i] = indices[j];
        indices[j] = temp;
    }
    
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            board[i][j].symbol = symbols[indices[i * GRID_SIZE + j] / 2];
            board[i][j].revealed = 0;
        }
    }
}

void printBoard(Card board[GRID_SIZE][GRID_SIZE]) {
    printf("   ");
    for (int j = 0; j < GRID_SIZE; j++) {
        printf(" %d ", j);
    }
    printf("\n");
    
    for (int i = 0; i < GRID_SIZE; i++) {
        printf("%d | ", i);
        for (int j = 0; j < GRID_SIZE; j++) {
            if (board[i][j].revealed) {
                printf(" %c ", board[i][j].symbol);
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
}

int checkMatch(Card board[GRID_SIZE][GRID_SIZE], int x1, int y1, int x2, int y2) {
    return board[x1][y1].symbol == board[x2][y2].symbol;
}

int main() {
    Card board[GRID_SIZE][GRID_SIZE];
    initializeBoard(board);
    
    int tries = 0;
    int matches = 0;
    
    while (matches < NUM_PAIRS && tries < MAX_TRIES) {
        printBoard(board);
        printf("Try %d: Enter the coordinates of the first card (row column): ", tries + 1);
        int x1, y1;
        scanf("%d %d", &x1, &y1);
        
        if (x1 < 0 || x1 >= GRID_SIZE || y1 < 0 || y1 >= GRID_SIZE || board[x1][y1].revealed) {
            printf("Invalid choice. Try again.\n");
            continue;
        }

        board[x1][y1].revealed = 1;
        printBoard(board);
        
        printf("Enter the coordinates of the second card (row column): ");
        int x2, y2;
        scanf("%d %d", &x2, &y2);
        
        if (x2 < 0 || x2 >= GRID_SIZE || y2 < 0 || y2 >= GRID_SIZE || board[x2][y2].revealed) {
            printf("Invalid choice. Try again.\n");
            board[x1][y1].revealed = 0;
            continue;
        }

        board[x2][y2].revealed = 1;
        printBoard(board);

        if (checkMatch(board, x1, y1, x2, y2)) {
            printf("Match found! You have uncovered %d pairs.\n", ++matches);
        } else {
            printf("No match. Try again.\n");
            board[x1][y1].revealed = 0;
            board[x2][y2].revealed = 0;
        }
        tries++;
    }
    
    if (matches == NUM_PAIRS) {
        printf("Congratulations! You've matched all pairs!\n");
    } else {
        printf("Game Over! You've used all your tries.\n");
    }

    return 0;
}