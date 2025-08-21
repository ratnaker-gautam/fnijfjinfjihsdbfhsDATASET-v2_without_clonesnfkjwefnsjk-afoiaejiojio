//Code Llama-13B DATASET v1.0 Category: Pathfinding algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position start;
    Position goal;
    int map[MAP_WIDTH][MAP_HEIGHT];
} Maze;

void print_maze(Maze maze) {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            if (i == maze.start.x && j == maze.start.y) {
                printf("S ");
            } else if (i == maze.goal.x && j == maze.goal.y) {
                printf("G ");
            } else {
                printf("%d ", maze.map[i][j]);
            }
        }
        printf("\n");
    }
}

int is_valid_position(Maze maze, Position pos) {
    return pos.x >= 0 && pos.x < MAP_WIDTH && pos.y >= 0 && pos.y < MAP_HEIGHT && maze.map[pos.x][pos.y] != -1;
}

void update_maze(Maze *maze, Position pos) {
    maze->map[pos.x][pos.y] = -1;
}

void bfs(Maze maze) {
    Position start = maze.start;
    Position goal = maze.goal;
    int visited[MAP_WIDTH][MAP_HEIGHT] = {0};
    visited[start.x][start.y] = 1;

    int queue[MAP_WIDTH * MAP_HEIGHT];
    int front = 0;
    int rear = 0;
    queue[rear++] = start.x * MAP_WIDTH + start.y;

    while (front < rear) {
        int pos = queue[front++];
        int x = pos / MAP_WIDTH;
        int y = pos % MAP_WIDTH;
        if (x == goal.x && y == goal.y) {
            break;
        }

        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0) {
                    continue;
                }
                int new_x = x + i;
                int new_y = y + j;
                if (is_valid_position(maze, (Position){new_x, new_y}) && !visited[new_x][new_y]) {
                    visited[new_x][new_y] = 1;
                    queue[rear++] = new_x * MAP_WIDTH + new_y;
                    update_maze(&maze, (Position){new_x, new_y});
                }
            }
        }
    }
}

int main() {
    Maze maze = {{0, 0}, {9, 9}, {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    }};

    print_maze(maze);
    bfs(maze);
    print_maze(maze);

    return 0;
}