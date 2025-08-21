//Falcon-180B DATASET v1.0 Category: Pac-Man Game Clone ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11
#define BOX_SIZE 3

char maze[HEIGHT][WIDTH];
int player_x, player_y;
int player_score = 0;
int player_lives = 3;
int game_over = 0;

void init_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = '#';
        }
    }
}

void draw_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int new_x = player_x + dx;
    int new_y = player_y + dy;

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT && maze[new_y][new_x]!= '#') {
        player_x = new_x;
        player_y = new_y;
    }
}

void draw_player() {
    printf("@");
}

int main() {
    srand(time(NULL));

    init_maze();
    player_x = 0;
    player_y = 0;

    while (!game_over) {
        system("clear");
        draw_maze();
        draw_player();

        int key = getchar();

        switch (key) {
            case 'w':
            case 'W':
                move_player(0, -1);
                break;
            case's':
            case 'S':
                move_player(0, 1);
                break;
            case 'a':
            case 'A':
                move_player(-1, 0);
                break;
            case 'd':
            case 'D':
                move_player(1, 0);
                break;
        }

        if (player_x == WIDTH - 1 && player_y == HEIGHT - 1) {
            game_over = 1;
        }
    }

    printf("\nGame Over! Your score is: %d\n", player_score);

    return 0;
}