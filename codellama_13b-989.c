//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_ROWS 10
#define MAX_COLS 10

typedef struct {
    int x;
    int y;
} Coord;

typedef struct {
    bool visited[MAX_ROWS][MAX_COLS];
    int num_visited;
} Maze;

void init_maze(Maze *maze) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            maze->visited[i][j] = false;
        }
    }
    maze->num_visited = 0;
}

void generate_maze(Maze *maze) {
    Coord current = {.x = rand() % MAX_ROWS, .y = rand() % MAX_COLS};
    maze->visited[current.x][current.y] = true;
    maze->num_visited++;

    while (maze->num_visited < (MAX_ROWS * MAX_COLS)) {
        int direction = rand() % 4;
        switch (direction) {
            case 0: // up
                if (current.x > 0 && !maze->visited[current.x - 1][current.y]) {
                    current.x--;
                    maze->visited[current.x][current.y] = true;
                    maze->num_visited++;
                }
                break;
            case 1: // down
                if (current.x < (MAX_ROWS - 1) && !maze->visited[current.x + 1][current.y]) {
                    current.x++;
                    maze->visited[current.x][current.y] = true;
                    maze->num_visited++;
                }
                break;
            case 2: // left
                if (current.y > 0 && !maze->visited[current.x][current.y - 1]) {
                    current.y--;
                    maze->visited[current.x][current.y] = true;
                    maze->num_visited++;
                }
                break;
            case 3: // right
                if (current.y < (MAX_COLS - 1) && !maze->visited[current.x][current.y + 1]) {
                    current.y++;
                    maze->visited[current.x][current.y] = true;
                    maze->num_visited++;
                }
                break;
        }
    }
}

void print_maze(Maze *maze) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (maze->visited[i][j]) {
                printf("O");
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
    init_maze(&maze);
    generate_maze(&maze);
    print_maze(&maze);

    return 0;
}