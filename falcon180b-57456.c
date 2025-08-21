//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define SPEED 5

void drawMaze(char maze[HEIGHT][WIDTH]);
void moveRobot(char maze[HEIGHT][WIDTH], int x, int y, int direction);

int main() {
    srand(time(NULL));
    char maze[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
    drawMaze(maze);

    int robotX = 0, robotY = 0;
    while (1) {
        system("clear");
        drawMaze(maze);
        printf("Robot position: (%d,%d)\n", robotX, robotY);
        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                moveRobot(maze, robotX, robotY, 0);
                break;
            case 2:
                moveRobot(maze, robotX, robotY, 1);
                break;
            case 3:
                moveRobot(maze, robotX, robotY, 2);
                break;
            case 4:
                moveRobot(maze, robotX, robotY, 3);
                break;
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}

void drawMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void moveRobot(char maze[HEIGHT][WIDTH], int x, int y, int direction) {
    int newX = x, newY = y;
    switch (direction) {
        case 0: // up
            newY--;
            break;
        case 1: // right
            newX++;
            break;
        case 2: // down
            newY++;
            break;
        case 3: // left
            newX--;
            break;
    }
    if (maze[newY][newX] == '.') {
        maze[y][x] = '.';
        maze[newY][newX] = '#';
        x = newX;
        y = newY;
    }
}