//Falcon-180B DATASET v1.0 Category: Pac-Man Game Clone ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define BOX_SIZE 2

char maze[HEIGHT][WIDTH];
int player_x, player_y;
int player_score = 0;
int game_over = 0;

void init_maze()
{
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2? 'X' : '.';
        }
    }
    player_x = rand() % (WIDTH - BOX_SIZE) + 1;
    player_y = rand() % (HEIGHT - BOX_SIZE) + 1;
    maze[player_y][player_x] = 'P';
}

void draw_maze()
{
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy)
{
    int new_x = player_x + dx;
    int new_y = player_y + dy;

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT && maze[new_y][new_x]!= 'X') {
        player_x = new_x;
        player_y = new_y;
        maze[player_y][player_x] = 'P';
    }
}

int main()
{
    srand(time(NULL));
    init_maze();

    while (!game_over) {
        draw_maze();
        printf("Score: %d\n", player_score);

        char key;
        scanf("%c", &key);

        switch (key) {
            case 'w':
                move_player(0, -1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case's':
                move_player(0, 1);
                break;
            case 'd':
                move_player(1, 0);
                break;
        }

        if (player_x == 0 && player_y == 0) {
            game_over = 1;
        }
    }

    return 0;
}