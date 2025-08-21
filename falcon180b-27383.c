//Falcon-180B DATASET v1.0 Category: Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char maze[HEIGHT][WIDTH];
int player_x = 0, player_y = 0;
int score = 0;

void init_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
}

void draw_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int move(int dx, int dy) {
    int nx = player_x + dx, ny = player_y + dy;
    if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == '.') {
        player_x = nx;
        player_y = ny;
        return 1;
    }
    return 0;
}

void game_over() {
    printf("\nGame Over!\n");
    printf("Your score is: %d\n", score);
}

int main() {
    srand(time(NULL));
    init_maze();
    draw_maze();

    while (1) {
        if (move(0, 1)) {
            score++;
        }
        draw_maze();
        usleep(100000);
    }

    return 0;
}