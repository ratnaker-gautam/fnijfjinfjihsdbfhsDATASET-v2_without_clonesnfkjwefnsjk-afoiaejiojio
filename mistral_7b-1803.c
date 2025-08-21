//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25
#define WALL '1'
#define PLAYER 'P'
#define EXIT 'E'
#define PATH '.'

int maze[WIDTH][HEIGHT];
int player_x = 0;
int player_y = 0;

void print_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[x][y]);
        }
        printf("\n");
    }
}

void generate_maze(int x, int y) {
    maze[x][y] = PATH;

    int directions[][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    srand(time(NULL));
    int direction = rand() % 4;

    int next_x = x + directions[direction][0];
    int next_y = y + directions[direction][1];

    if (next_x >= 0 && next_x < WIDTH && next_y >= 0 && next_y < HEIGHT && maze[next_x][next_y] == WALL) {
        maze[x][y] = WALL;
        maze[next_x][next_y] = PATH;
        generate_maze(next_x, next_y);
    } else {
        direction = (direction + 1) % 4;
        generate_maze(x, y);
    }
}

void move_player(int dx, int dy) {
    player_x += dx;
    player_y += dy;

    maze[player_x][player_y] = PLAYER;

    if (maze[player_x][player_y] == EXIT) {
        printf("Congratulations! You have escaped the maze.\n");
        exit(0);
    }

    maze[player_x - dx][player_y] = PATH;
    maze[player_x + dx][player_y] = PATH;
    maze[player_x][player_y - dy] = PATH;
    maze[player_x][player_y + dy] = PATH;
}

void handle_input() {
    char input;
    scanf("%c", &input);

    switch (input) {
        case 'w':
            move_player(0, -1);
            break;
        case 's':
            move_player(0, 1);
            break;
        case 'a':
            move_player(-1, 0);
            break;
        case 'd':
            move_player(1, 0);
            break;
        default:
            printf("Invalid input. Use w, a, s, or d to move.\n");
    }
}

int main() {
    generate_maze(0, 0);
    print_maze();

    while (1) {
        handle_input();
        print_maze();
    }

    return 0;
}