//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct cell {
    char walls[4];
} cell;

typedef struct maze {
    int width;
    int height;
    cell** cells;
} maze;

maze* createMaze(int width, int height) {
    maze* m = (maze*)malloc(sizeof(maze));
    if (m == NULL) {
        printf("Error: Could not allocate memory for the maze.\n");
        return NULL;
    }

    m->width = width;
    m->height = height;

    m->cells = (cell**)malloc(sizeof(cell*) * height);
    if (m->cells == NULL) {
        printf("Error: Could not allocate memory for the cells.\n");
        free(m);
        return NULL;
    }

    for (int i = 0; i < height; i++) {
        m->cells[i] = (cell*)malloc(sizeof(cell) * width);
        if (m->cells[i] == NULL) {
            printf("Error: Could not allocate memory for the cells.\n");
            for (int j = 0; j < i; j++) {
                free(m->cells[j]);
            }
            free(m->cells);
            free(m);
            return NULL;
        }
    }

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            m->cells[i][j].walls[0] = 1;  // Top wall
            m->cells[i][j].walls[1] = 1;  // Right wall
            m->cells[i][j].walls[2] = 1;  // Bottom wall
            m->cells[i][j].walls[3] = 1;  // Left wall
        }
    }

    return m;
}

void deleteMaze(maze* m) {
    if (m == NULL) {
        return;
    }

    for (int i = 0; i < m->height; i++) {
        free(m->cells[i]);
    }
    free(m->cells);
    free(m);
}

void printMaze(maze* m) {
    for (int i = 0; i < m->height; i++) {
        for (int j = 0; j < m->width; j++) {
            if (j == 0 || m->cells[i][j].walls[3]) {
                printf("|");
            } else {
                printf(" ");
            }

            if (m->cells[i][j].walls[0]) {
                printf("-");
            } else {
                printf(" ");
            }
        }
        printf("|\n");
    }
}

int solveMaze(maze* m, int x, int y) {
    if (x == m->width - 1 && y == m->height - 1) {
        return 1;
    }

    if (m->cells[y][x].walls[0] && solveMaze(m, x, y - 1)) {
        return 1;
    }

    if (m->cells[y][x].walls[1] && solveMaze(m, x + 1, y)) {
        return 1;
    }

    if (m->cells[y][x].walls[2] && solveMaze(m, x, y + 1)) {
        return 1;
    }

    if (m->cells[y][x].walls[3] && solveMaze(m, x - 1, y)) {
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));

    int width = 20;
    int height = 20;

    maze* m = createMaze(width, height);
    if (m == NULL) {
        return 1;
    }

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (rand() % 2) {
                m->cells[i][j].walls[0] = 0;
            }
            if (rand() % 2) {
                m->cells[i][j].walls[1] = 0;
            }
            if (rand() % 2) {
                m->cells[i][j].walls[2] = 0;
            }
            if (rand() % 2) {
                m->cells[i][j].walls[3] = 0;
            }
        }
    }

    printMaze(m);

    if (solveMaze(m, 0, 0)) {
        printf("The maze has been solved!\n");
    } else {
        printf("The maze could not be solved.\n");
    }

    deleteMaze(m);

    return 0;
}