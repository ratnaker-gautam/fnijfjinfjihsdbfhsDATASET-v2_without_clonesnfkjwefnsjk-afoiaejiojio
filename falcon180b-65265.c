//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define START_X 0
#define START_Y 0
#define END_X WIDTH - 1
#define END_Y HEIGHT - 1

int maze[HEIGHT][WIDTH];

void generate_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2;
        }
    }
    maze[0][0] = 0;
    maze[HEIGHT - 1][WIDTH - 1] = 0;
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 0) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

int check_win() {
    return maze[END_Y][END_X] == 0;
}

void move(int *x, int *y, int dx, int dy) {
    if ((*x + dx >= 0 && *x + dx < WIDTH) &&
        (*y + dy >= 0 && *y + dy < HEIGHT)) {
        *x += dx;
        *y += dy;
    }
}

int main() {
    srand(time(NULL));
    generate_maze();
    print_maze();

    int player_x = START_X;
    int player_y = START_Y;

    while (!check_win()) {
        char key;
        scanf("%c", &key);

        switch (key) {
            case 'w':
                move(&player_y, &player_x, -1, 0);
                break;
            case's':
                move(&player_y, &player_x, 1, 0);
                break;
            case 'a':
                move(&player_y, &player_x, 0, -1);
                break;
            case 'd':
                move(&player_y, &player_x, 0, 1);
                break;
            default:
                break;
        }

        print_maze();
        if (check_win()) {
            printf("Congratulations! You won!\n");
        }
    }

    return 0;
}