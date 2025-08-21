//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#define WIDTH 50
#define HEIGHT 50
#define DEPTH 5
#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

char tree[WIDTH][WIDTH];
int x, y, direction, depth;

void drawTree(int x, int y, int depth)
{
    if (depth > DEPTH)
        return;

    tree[x][y] = depth % 2 == 0 ? '#' : ' ';
    if (tree[x][y] == ' ') {
        switch (direction) {
        case LEFT:
            x--;
            break;
        case RIGHT:
            x++;
            break;
        case UP:
            y--;
            break;
        case DOWN:
            y++;
            break;
        }

        drawTree(x, y, depth + 1);
        x = x > 0 ? x - 1 : x;
        y = y > 0 ? y - 1 : y;

        direction = (direction + 1) % 4;
    }
}

int main(void)
{
    x = WIDTH / 2;
    y = HEIGHT / 2;
    direction = 0;
    depth = 0;

    memset(tree, ' ', sizeof(tree));
    tree[WIDTH / 2][HEIGHT / 2] = '#';

    drawTree(x, y, depth);

    for (size_t i = 0; i < HEIGHT; i++) {
        for (size_t j = 0; j < WIDTH; j++)
            putchar(tree[j][i]);
        putchar('\n');
    }

    return EXIT_SUCCESS;
}