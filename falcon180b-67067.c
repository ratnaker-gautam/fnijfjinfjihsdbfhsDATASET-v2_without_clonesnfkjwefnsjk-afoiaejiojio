//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define MAX_SCORE 100

char maze[ROWS][COLS];
int playerRow, playerCol;
int score;

void generateMaze();
void drawMaze();
void movePlayer(int direction);

int main() {
    srand(time(NULL));
    generateMaze();
    drawMaze();

    while(score < MAX_SCORE) {
        int choice;
        printf("Score: %d\n", score);
        printf("Move: ");
        scanf("%d", &choice);
        movePlayer(choice);
        drawMaze();
    }

    printf("Congratulations! You won with a score of %d!\n", score);
    return 0;
}

void generateMaze() {
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Set starting position
    playerRow = rand() % ROWS;
    playerCol = rand() % COLS;
    maze[playerRow][playerCol] = '@';
}

void drawMaze() {
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void movePlayer(int direction) {
    int newRow, newCol;

    switch(direction) {
        case 0: // Up
            newRow = playerRow - 1;
            break;
        case 1: // Down
            newRow = playerRow + 1;
            break;
        case 2: // Left
            newCol = playerCol - 1;
            break;
        case 3: // Right
            newCol = playerCol + 1;
            break;
        default:
            return;
    }

    if(maze[newRow][newCol] == '.') {
        playerRow = newRow;
        playerCol = newCol;
        score++;
    }
}