//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_TREES 1000
#define MAX_BRANCHES 10
#define MAX_LEAVES 20
#define LEAF_SIZE 5
#define BRANCH_ANGLE 25
#define TRUNK_WIDTH 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point base;
    int height;
    int branches[MAX_BRANCHES];
} Tree;

void init_tree(Tree *tree, int x, int y, int height) {
    tree->base.x = x;
    tree->base.y = y;
    tree->height = height;
    for (int i = 0; i < MAX_BRANCHES; i++) {
        tree->branches[i] = -1;
    }
}

void draw_tree(Tree *tree) {
    int trunk_height = tree->height / 3;
    for (int i = 0; i < tree->height; i++) {
        int branch_length = (tree->height - i) * (WIDTH - 2 * TRUNK_WIDTH) / tree->height;
        int branch_angle = BRANCH_ANGLE * i;
        int branch_x = tree->base.x + cos(branch_angle) * branch_length;
        int branch_y = tree->base.y + sin(branch_angle) * branch_length;
        if (i < trunk_height) {
            for (int j = 0; j < 2; j++) {
                int leaf_x = branch_x + cos(branch_angle + j * M_PI / 6) * LEAF_SIZE;
                int leaf_y = branch_y + sin(branch_angle + j * M_PI / 6) * LEAF_SIZE;
                printf("%c", 219);
            }
        } else {
            int branch_index = rand() % MAX_BRANCHES;
            while (tree->branches[branch_index]!= -1) {
                branch_index = rand() % MAX_BRANCHES;
            }
            tree->branches[branch_index] = i;
            Tree child_tree;
            init_tree(&child_tree, branch_x, branch_y, tree->height * 2 / 3);
            draw_tree(&child_tree);
        }
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < MAX_TREES; i++) {
        Tree tree;
        init_tree(&tree, rand() % WIDTH, rand() % HEIGHT, rand() % (HEIGHT - 50) + 50);
        draw_tree(&tree);
    }
    return 0;
}