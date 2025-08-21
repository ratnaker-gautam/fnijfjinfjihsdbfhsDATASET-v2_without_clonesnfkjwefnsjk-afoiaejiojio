//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BOARD_SIZE 4
#define MAX_TRIES 3
#define COLOR_COUNT 6
#define NAME_SIZE 30

// Futuristic colors
const char* colors[COLOR_COUNT] = {
    "\033[31m", // Red
    "\033[32m", // Green
    "\033[34m", // Blue
    "\033[35m", // Magenta
    "\033[33m", // Yellow
    "\033[36m"  // Cyan
};

void clearScreen() {
    // Using ANSI escape code to clear the screen
    printf("\033[H\033[J");
}

void displayBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    clearScreen();
    printf("=== Futuristic Memory Game ===\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                printf("[ ] ");
            } else {
                printf("[%c] ", board[i][j]);
            }
        }
        printf("\n");
    }
}

void initializeGame(char board[BOARD_SIZE][BOARD_SIZE]) {
    int colorPairs[COLOR_COUNT];
    for (int i = 0; i < COLOR_COUNT; i++) {
        colorPairs[i] = 2;
    }

    // Randomly fill the board with colors
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            while (1) {
                int colorIndex = rand() % COLOR_COUNT;
                if (colorPairs[colorIndex] > 0) {
                    board[i][j] = 'A' + colorIndex; // Assign letters A-F for the colors
                    colorPairs[colorIndex]--;
                    break;
                }
            }
        }
    }
}

void playMemoryGame(char board[BOARD_SIZE][BOARD_SIZE]) {
    char revealed[BOARD_SIZE][BOARD_SIZE];
    memset(revealed, ' ', sizeof(revealed));

    int pairsFound = 0;
    int totalPairs = COLOR_COUNT;
    
    while (pairsFound < totalPairs) {
        displayBoard(revealed);
        printf("Select two positions (i j) to reveal: ");
        
        int x1, y1, x2, y2;
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
        
        if (x1 < 0 || x1 >= BOARD_SIZE || y1 < 0 || y1 >= BOARD_SIZE ||
            x2 < 0 || x2 >= BOARD_SIZE || y2 < 0 || y2 >= BOARD_SIZE) {
            printf("Invalid positions. Try again.\n");
            continue;
        }

        if (revealed[x1][y1] != ' ' || revealed[x2][y2] != ' ') {
            printf("One or both positions are already revealed. Try again.\n");
            continue;
        }

        // Reveal the selected positions
        revealed[x1][y1] = board[x1][y1];
        revealed[x2][y2] = board[x2][y2];
        displayBoard(revealed);
        
        if (board[x1][y1] == board[x2][y2]) {
            printf("You found a pair: %c %c!\n", board[x1][y1], board[x2][y2]);
            pairsFound++;
        } else {
            printf("No match. Try again.\n");
            sleep(2);

            revealed[x1][y1] = ' ';
            revealed[x2][y2] = ' ';
        }
    }

    printf("Congratulations! You've matched all pairs!\n");
}

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    memset(board, ' ', sizeof(board));
    initializeGame(board);
    playMemoryGame(board);
    return 0;
}