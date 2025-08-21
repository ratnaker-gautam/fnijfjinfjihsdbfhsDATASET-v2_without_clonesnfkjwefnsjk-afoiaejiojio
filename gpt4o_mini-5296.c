//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define N 4 // Grid Dimension
#define EMPTY ' '
#define MAX_TRIES 20

char board[N][N];
char tempBoard[N][N];
int revealed[N][N];
int pairsCount = 0;

void initBoard();
void shuffleAndPlace();
void displayBoard(int reveal);
void revealCell(int x, int y);
int isMatch(int x1, int y1, int x2, int y2);
int isGameWon();
void getInput(int *x, int *y);
void playGame();

int main() {
    srand(time(NULL));
    initBoard();
    playGame();
    return 0;
}

void initBoard() {
    memset(revealed, 0, sizeof(revealed));
    pairsCount = 0;
    shuffleAndPlace();
}

void shuffleAndPlace() {
    char symbols[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    char temp[2 * N * N / 2];
    for (int i = 0; i < N * N / 2; i++) {
        temp[i * 2] = symbols[i];
        temp[i * 2 + 1] = symbols[i];
    }

    for (int i = 0; i < N * N; i++) {
        int j = rand() % (N * N);
        char t = temp[i];
        temp[i] = temp[j];
        temp[j] = t;
    }

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            board[i][j] = temp[i * N + j];
}

void displayBoard(int reveal) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (revealed[i][j] || reveal) {
                printf("[%c]", board[i][j]);
            } else {
                printf("[ ]");
            }
        }
        printf("\n");
    }
}

void revealCell(int x, int y) {
    revealed[x][y] = 1;
}

int isMatch(int x1, int y1, int x2, int y2) {
    return board[x1][y1] == board[x2][y2];
}

int isGameWon() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (!revealed[i][j]) return 0;
    return 1;
}

void getInput(int *x, int *y) {
    printf("Enter coordinates (row and column from 0 to %d): ", N - 1);
    scanf("%d %d", x, y);
    while (*x < 0 || *x >= N || *y < 0 || *y >= N || revealed[*x][*y]) {
        printf("Invalid input, try again: ");
        scanf("%d %d", x, y);
    }
}

void playGame() {
    int tries = 0;
    int firstX, firstY, secondX, secondY;

    while (tries < MAX_TRIES) {
        displayBoard(0);
        getInput(&firstX, &firstY);
        revealCell(firstX, firstY);
        displayBoard(0);

        getInput(&secondX, &secondY);
        revealCell(secondX, secondY);
        displayBoard(1);

        if (isMatch(firstX, firstY, secondX, secondY)) {
            printf("Match Found!\n");
            pairsCount++;
        } else {
            printf("No Match! Try Again.\n");
            sleep(2); // Pause to let player see the board
            revealed[firstX][firstY] = 0;
            revealed[secondX][secondY] = 0;
        }

        if (isGameWon()) {
            printf("Congratulations! You've won the game!\n");
            displayBoard(1);
            return;
        }

        tries++;
    }
    printf("Game Over! You've exhausted all your tries.\n");
}