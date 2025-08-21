//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11
#define WALL 0
#define PATH 1
#define PLAYER 2

typedef struct {
    int x, y;
} Point;

char maze[WIDTH][HEIGHT];
Point player;

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[j][i]);
        }
        printf("\n");
    }
}

void generate_maze(int x, int y) {
    maze[x][y] = PATH;

    int dx[4] = {-1, 1, 1, -1};
    int dy[4] = {-1, -1, 1, 1};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[nx][ny] == WALL) {
            maze[nx][ny] = PATH;
            maze[x + dx[i]/2][y + dy[i]/2] = PATH;
            generate_maze(nx, ny);
        }
    }
}

void move_player(int dx, int dy) {
    player.x += dx;
    player.y += dy;

    if (maze[player.x][player.y] == WALL) {
        player.x -= dx;
        player.y -= dy;
        printf("You hit a wall. Try another direction.\n");
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = WALL;
        }
    }

    generate_maze(rand() % WIDTH, rand() % HEIGHT);
    maze[WIDTH/2][HEIGHT/2] = PLAYER;

    while (1) {
        print_maze();
        int dx, dy;
        scanf("%d %d", &dx, &dy);

        move_player(dx, dy);

        if (maze[player.x][player.y] == PATH && player.x == WIDTH-1 && player.y == HEIGHT-1) {
            printf("Congratulations! You have found the exit.\n");
            break;
        }
    }

    return 0;
}