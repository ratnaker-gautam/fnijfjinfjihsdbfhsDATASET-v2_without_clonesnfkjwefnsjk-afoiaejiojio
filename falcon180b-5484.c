//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define R 0
#define L 1
#define F 2
#define B 3

#define W 0
#define X 1
#define Y 2
#define Z 3

int maze[4][4] = {
    {1, 1, 0, 0},
    {1, 0, 0, 0},
    {0, 1, 0, 0},
    {0, 0, 0, 0}
};

int pos[2] = {0, 0};
int dir = F;
int next_dir = F;

void draw_maze() {
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else if (maze[i][j] == 0) {
                printf(" ");
            } else {
                printf("X");
            }
        }
        printf("\n");
    }
}

void move() {
    switch (dir) {
        case F:
            pos[0]++;
            break;
        case B:
            pos[0]--;
            break;
        case L:
            pos[1]--;
            break;
        case R:
            pos[1]++;
            break;
    }
}

void turn_left() {
    switch (dir) {
        case F:
            next_dir = L;
            break;
        case B:
            next_dir = R;
            break;
        case L:
            next_dir = B;
            break;
        case R:
            next_dir = F;
            break;
    }
}

void turn_right() {
    switch (dir) {
        case F:
            next_dir = R;
            break;
        case B:
            next_dir = L;
            break;
        case L:
            next_dir = F;
            break;
        case R:
            next_dir = B;
            break;
    }
}

int main() {
    srand(time(NULL));
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            maze[i][j] = rand() % 3;
        }
    }
    draw_maze();
    while (1) {
        printf("Current position: (%d, %d)\n", pos[0], pos[1]);
        printf("Current direction: ");
        switch (dir) {
            case F:
                printf("forward\n");
                break;
            case B:
                printf("backward\n");
                break;
            case L:
                printf("left\n");
                break;
            case R:
                printf("right\n");
                break;
        }
        printf("Next turn: ");
        switch (next_dir) {
            case F:
                printf("forward\n");
                break;
            case B:
                printf("backward\n");
                break;
            case L:
                printf("left\n");
                break;
            case R:
                printf("right\n");
                break;
        }
        printf("Press any key to continue...\n");
        getchar();
        move();
        turn_left();
        turn_right();
        draw_maze();
    }
    return 0;
}