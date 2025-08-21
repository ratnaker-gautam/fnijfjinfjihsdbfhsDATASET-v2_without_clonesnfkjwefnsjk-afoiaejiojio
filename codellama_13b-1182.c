//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 100
#define MAP_HEIGHT 50
#define WALL_CHAR '#'
#define FLOOR_CHAR ' '
#define PLAYER_CHAR '@'

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    int width;
    int height;
    char map[MAP_WIDTH][MAP_HEIGHT];
} Maze;

void init_maze(Maze *maze) {
    srand(time(NULL));
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            maze->map[x][y] = WALL_CHAR;
        }
    }
}

void generate_maze(Maze *maze) {
    Position current_position = {0, 0};
    while (current_position.x < MAP_WIDTH && current_position.y < MAP_HEIGHT) {
        int direction = rand() % 4;
        switch (direction) {
            case 0: // up
                if (current_position.y > 0 && maze->map[current_position.x][current_position.y - 1] == WALL_CHAR) {
                    maze->map[current_position.x][current_position.y - 1] = FLOOR_CHAR;
                    current_position.y--;
                }
                break;
            case 1: // right
                if (current_position.x < MAP_WIDTH - 1 && maze->map[current_position.x + 1][current_position.y] == WALL_CHAR) {
                    maze->map[current_position.x + 1][current_position.y] = FLOOR_CHAR;
                    current_position.x++;
                }
                break;
            case 2: // down
                if (current_position.y < MAP_HEIGHT - 1 && maze->map[current_position.x][current_position.y + 1] == WALL_CHAR) {
                    maze->map[current_position.x][current_position.y + 1] = FLOOR_CHAR;
                    current_position.y++;
                }
                break;
            case 3: // left
                if (current_position.x > 0 && maze->map[current_position.x - 1][current_position.y] == WALL_CHAR) {
                    maze->map[current_position.x - 1][current_position.y] = FLOOR_CHAR;
                    current_position.x--;
                }
                break;
        }
    }
}

void display_maze(Maze *maze) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%c", maze->map[x][y]);
        }
        printf("\n");
    }
}

int main() {
    Maze maze;
    init_maze(&maze);
    generate_maze(&maze);
    display_maze(&maze);
    return 0;
}