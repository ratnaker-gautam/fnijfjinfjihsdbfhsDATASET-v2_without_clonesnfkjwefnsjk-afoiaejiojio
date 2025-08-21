//MISTRAL-7B DATASET v1.0 Category: Haunted House Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
} point;

char map[HEIGHT][WIDTH];
point ghost, player;
int score = 0;

void print_map() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            putchar(map[i][j]);
            fflush(stdout);
            usleep(50000);
        }
        putchar('\n');
    }
}

void init() {
    int i, j;
    memset(map, '.', sizeof(map));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                map[i][j] = '#';
            }
            if (i == HEIGHT / 2 && j == WIDTH / 2) {
                map[i][j] = 'P';
                player.x = j;
                player.y = i;
            }
        }
    }

    srand(time(NULL));
    do {
        ghost.x = rand() % (WIDTH - 2) + 1;
        ghost.y = rand() % (HEIGHT - 2) + 1;
    } while (map[ghost.y][ghost.x] == '#');
    map[ghost.y][ghost.x] = 'G';
}

void move_ghost() {
    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};
    int rand_num = rand() % 4;

    int nx = ghost.x + dx[rand_num];
    int ny = ghost.y + dy[rand_num];

    if (map[ny][nx] != '#') {
        ghost.x = nx;
        ghost.y = ny;
        map[ghost.y][ghost.x] = 'G';
    }
}

void move_player(int dx, int dy) {
    player.x += dx;
    player.y += dy;

    if (map[player.y][player.x] == '#') {
        player.x -= dx;
        player.y -= dy;
    } else {
        map[player.y][player.x] = 'P';
        map[player.y + dy][player.x + dx] = '.';
        score++;
    }
}

int main() {
    init();

    while (1) {
        print_map();
        move_ghost();

        int dx, dy;
        scanf("%d%d", &dx, &dy);
        move_player(dx, dy);

        if (player.x == ghost.x && player.y == ghost.y) {
            printf("Game Over! Your score is: %d\n", score);
            break;
        }

        usleep(100000);
    }

    return 0;
}