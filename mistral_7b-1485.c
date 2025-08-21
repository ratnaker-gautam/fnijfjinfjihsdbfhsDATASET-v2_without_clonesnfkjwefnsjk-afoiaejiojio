//MISTRAL-7B DATASET v1.0 Category: Fractal Generation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define MAX_DEPTH 10
#define WIDTH 81
#define HEIGHT 21

typedef struct {
    double x, y;
} point;

typedef struct {
    point top_left;
    int depth;
} node;

char *happy_tree_colors[5] = {
    "[0;32m", // green
    "[1;31m",  // red
    "[1;33m",  // yellow
    "[0;35m",  // magenta
    "[1;34m"   // blue
};

bool within_bounds(point p, node n) {
    return p.x >= n.top_left.x && p.x <= n.top_left.x + pow(2, n.depth) &&
           p.y >= n.top_left.y && p.y <= n.top_left.y + pow(2, n.depth);
}

void generate_branch(point start, node *node_ptr, int depth) {
    double angle = 0.8 * M_PI;
    double length = pow(2, depth);
    point end;

    end.x = start.x + length * cos(angle);
    end.y = start.y + length * sin(angle);

    node *new_node = calloc(1, sizeof(node));
    if (!new_node) {
        fprintf(stderr, "Memory allocation error!\n");
        exit(EXIT_FAILURE);
    }

    new_node->depth = depth + 1;
    new_node->top_left.x = end.x;
    new_node->top_left.y = end.y;

    printf("\033[%d;%dH%s", (int)(new_node->top_left.y + HEIGHT / 2), (int)(new_node->top_left.x + WIDTH / 2), happy_tree_colors[depth % 5]);

    if (depth < MAX_DEPTH) {
        generate_branch(start, new_node, depth + 1);
        generate_branch(end, new_node, depth + 1);
    }

    free(new_node);
}

int main() {
    srand(time(NULL));
    node root = {(point){WIDTH / 2, HEIGHT / 2}, 0};
    generate_branch((point){WIDTH / 2, HEIGHT / 2}, &root, 0);

    printf("\033[2J"); // clear the terminal
    printf("\033[%d;%dH%s", (int)(root.top_left.y + HEIGHT / 2), (int)(root.top_left.x + WIDTH / 2), "\033[0m"); // reset terminal color

    return EXIT_SUCCESS;
}