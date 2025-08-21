//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define PLAYER_CHAR '@'
#define WALL_CHAR '#'
#define ENEMY_CHAR 'E'
#define TREASURE_CHAR '$'

void generate_maze(char maze[HEIGHT][WIDTH]);
void print_maze(const char maze[HEIGHT][WIDTH]);
int move(int x, int y, int dx, int dy, char maze[HEIGHT][WIDTH]);

int main() {
    srand(time(NULL));

    char maze[HEIGHT][WIDTH];
    generate_maze(maze);

    int player_x = 0;
    int player_y = 0;

    while (1) {
        system("clear");
        print_maze(maze);

        char key;
        scanf("%c", &key);

        switch (key) {
            case 'w':
                player_y -= 1;
                break;
            case's':
                player_y += 1;
                break;
            case 'a':
                player_x -= 1;
                break;
            case 'd':
                player_x += 1;
                break;
            default:
                break;
        }

        player_x = (player_x + WIDTH) % WIDTH;
        player_y = (player_y + HEIGHT) % HEIGHT;

        if (maze[player_y][player_x] == TREASURE_CHAR) {
            printf("You found the treasure! Press any key to exit.\n");
            getchar();
            exit(0);
        }
    }

    return 0;
}

void generate_maze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            maze[i][j] = WALL_CHAR;
        }
    }

    int start_x = rand() % WIDTH;
    int start_y = rand() % HEIGHT;
    maze[start_y][start_x] = PLAYER_CHAR;

    while (1) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (maze[y][x] == WALL_CHAR) {
            maze[y][x] = ENEMY_CHAR;
        }
    }
}

void print_maze(const char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int move(int x, int y, int dx, int dy, char maze[HEIGHT][WIDTH]) {
    int nx = x + dx;
    int ny = y + dy;

    if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx]!= WALL_CHAR) {
        return 1;
    }

    return 0;
}