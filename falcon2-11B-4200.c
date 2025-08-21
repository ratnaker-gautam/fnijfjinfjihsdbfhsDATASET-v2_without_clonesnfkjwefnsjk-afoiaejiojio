//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int width;
    int height;
    int start_x;
    int start_y;
    int goal_x;
    int goal_y;
    int walls[100][100];
    int visited[100][100];
} Maze;

void initialize_maze(Maze *maze) {
    maze->width = 20;
    maze->height = 20;
    maze->start_x = 10;
    maze->start_y = 10;
    maze->goal_x = 10;
    maze->goal_y = 10;
    for (int i = 0; i < maze->width; i++) {
        for (int j = 0; j < maze->height; j++) {
            maze->walls[i][j] = 0;
            maze->visited[i][j] = 0;
        }
    }
}

void generate_maze(Maze *maze) {
    Point start_point = {maze->start_x, maze->start_y};
    Point goal_point = {maze->goal_x, maze->goal_y};
    Point current_point = start_point;
    int open_count = 0;

    while (open_count < maze->width * maze->height) {
        open_count = 0;

        for (int i = 0; i < maze->width * maze->height; i++) {
            int x = i % maze->width;
            int y = i / maze->width;

            if (maze->walls[x][y] == 0) {
                maze->visited[x][y] = 1;
                open_count++;
            }
        }

        int random_point = rand() % (maze->width * maze->height);
        int x = random_point % maze->width;
        int y = random_point / maze->width;

        if (maze->visited[x][y] == 0 && maze->walls[x][y] == 0) {
            maze->walls[x][y] = 1;

            if (x == goal_point.x && y == goal_point.y) {
                break;
            }

            current_point.x = x;
            current_point.y = y;
        }
    }
}

void draw_maze(Maze *maze) {
    for (int i = 0; i < maze->width; i++) {
        for (int j = 0; j < maze->height; j++) {
            if (maze->visited[i][j] == 1) {
                printf("*");
            } else if (maze->walls[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Maze maze;
    initialize_maze(&maze);
    generate_maze(&maze);

    draw_maze(&maze);

    return 0;
}