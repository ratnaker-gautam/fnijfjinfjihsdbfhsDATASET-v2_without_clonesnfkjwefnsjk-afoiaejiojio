//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 20

enum DIRECTION {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

void draw_maze(char maze[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void generate_maze(char maze[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
}

void move(int *x, int *y, enum DIRECTION dir) {
    switch (dir) {
        case UP:
            (*y)--;
            break;
        case DOWN:
            (*y)++;
            break;
        case LEFT:
            (*x)--;
            break;
        case RIGHT:
            (*x)++;
            break;
    }
}

int main() {
    srand(time(NULL));

    char maze[NUM_ROWS][NUM_COLS];
    generate_maze(maze);

    int x = 0, y = 0;

    while (1) {
        system("clear");
        draw_maze(maze);
        printf("You are at (%d, %d)\n", x, y);

        char key;
        scanf("%c", &key);

        move(&x, &y, key == 'w'? UP : key =='s'? DOWN : key == 'a'? LEFT : RIGHT);

        if (maze[y][x] == '#') {
            printf("You hit a wall!\n");
        } else if (maze[y][x] == 'E') {
            printf("You found the exit!\n");
            break;
        }
    }

    return 0;
}