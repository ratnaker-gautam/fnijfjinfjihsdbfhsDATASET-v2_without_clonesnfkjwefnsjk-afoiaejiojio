//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: paranoid
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTS 100
#define MIN_COLOR 1
#define MAX_COLOR 10

bool graph[MAX_VERTS][MAX_VERTS];
int coloring[MAX_VERTS];
bool safe_color[MAX_VERTS][MAX_COLOR];

void init_safe_color() {
    int i, j, k;
    for (i = 0; i < MAX_VERTS; i++) {
        for (j = 0; j < MAX_COLOR; j++) {
            safe_color[i][j] = true;
        }
    }
}

void check_neighbors(int vert, int col) {
    int i;
    for (i = 0; i < MAX_VERTS; i++) {
        if (graph[i][vert] && coloring[i] != -1 && abs(coloring[i] - col) <= 1) {
            safe_color[vert][col] = false;
        }
    }
}

bool is_safe_color(int vert, int col) {
    if (coloring[vert] != -1 && abs(coloring[vert] - col) <= 1) {
        return false;
    }

    check_neighbors(vert, col);
    return safe_color[vert][col];
}

void backtrack(int curr_vert, int curr_color) {
    if (curr_vert >= MAX_VERTS) {
        printf("Graph colored successfully.\n");
        exit(EXIT_SUCCESS);
    }

    int i;
    for (i = MIN_COLOR; i <= MAX_COLOR; i++) {
        if (is_safe_color(curr_vert, i)) {
            coloring[curr_vert] = i;
            backtrack(curr_vert + 1, i);
            break;
        }
    }

    if (i > MAX_COLOR) {
        printf("This graph cannot be colored with %d colors.\n", MAX_COLOR);
        exit(EXIT_FAILURE);
    }
}

int main() {
    int i, j;

    srand(time(NULL));

    for (i = 0; i < MAX_VERTS; i++) {
        for (j = i; j < MAX_VERTS; j++) {
            if (i != j) {
                graph[i][j] = (rand() % 2);
                graph[j][i] = graph[i][j];
            }
        }
    }

    init_safe_color();

    coloring[-1] = -1;
    backtrack(0, MIN_COLOR);

    return 0;
}