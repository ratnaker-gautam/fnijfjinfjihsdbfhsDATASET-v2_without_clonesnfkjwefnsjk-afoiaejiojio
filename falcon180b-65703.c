//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: light-weight
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define WIDTH 20
#define HEIGHT 10

void generateMaze(char maze[HEIGHT][WIDTH]);
void printMaze(char maze[HEIGHT][WIDTH]);
int checkSolution(int maze[HEIGHT][WIDTH], int x, int y);

int main() {
    srand(time(NULL));
    char maze[HEIGHT][WIDTH];
    generateMaze(maze);
    printMaze(maze);
    int solution = 0;
    int startX, startY;
    while (!solution) {
        int x, y;
        printf("Enter starting position (x y): ");
        scanf("%d %d", &x, &y);
        if (checkSolution(maze, x, y)) {
            startX = x;
            startY = y;
            solution = 1;
        } else {
            printf("Invalid starting position.\n");
        }
    }
    int endX, endY;
    printf("Enter ending position (x y): ");
    scanf("%d %d", &endX, &endY);
    if (checkSolution(maze, endX, endY)) {
        printf("Solution found!\n");
    } else {
        printf("No solution found.\n");
    }
    return 0;
}

void generateMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 0) {
                printf("  ");
            } else {
                printf("# ");
            }
        }
        printf("\n");
    }
}

int checkSolution(int maze[HEIGHT][WIDTH], int x, int y) {
    int count = 1;
    while (x < HEIGHT - 1 && y < WIDTH - 1 && maze[x][y] == 0) {
        if (maze[x][y + 1] == 0) {
            x++;
            y++;
            count++;
        } else if (maze[x + 1][y] == 0) {
            x++;
        } else {
            y++;
        }
    }
    if (x == HEIGHT - 1 && y == WIDTH - 1) {
        return 1;
    } else {
        return 0;
    }
}