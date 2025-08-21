//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 5
#define WIDTH 5
#define ROOMS 10
#define GHOST_ROOM 9
#define NUM_GHOSTS 3

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

struct Room {
    int x, y;
    char symbol;
};

void generate_maze(struct Room maze[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j].x = i;
            maze[i][j].y = j;
            maze[i][j].symbol = '#';
        }
    }

    int start_x = rand() % HEIGHT;
    int start_y = rand() % WIDTH;
    maze[start_x][start_y].symbol = 'S';

    int end_x = rand() % HEIGHT;
    int end_y = rand() % WIDTH;
    maze[end_x][end_y].symbol = 'E';

    int ghost_room_x = rand() % HEIGHT;
    int ghost_room_y = rand() % WIDTH;
    maze[ghost_room_x][ghost_room_y].symbol = 'G';

    for (i = 0; i < NUM_GHOSTS; i++) {
        int ghost_x = rand() % HEIGHT;
        int ghost_y = rand() % WIDTH;
        while (maze[ghost_x][ghost_y].symbol!= '#') {
            ghost_x = rand() % HEIGHT;
            ghost_y = rand() % WIDTH;
        }
        maze[ghost_x][ghost_y].symbol = 'G';
    }
}

void print_maze(struct Room maze[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c ", maze[i][j].symbol);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    struct Room maze[HEIGHT][WIDTH];
    generate_maze(maze);

    print_maze(maze);

    return 0;
}