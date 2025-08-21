//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

typedef struct {
    int x, y;
} Point;

char maze[WIDTH][HEIGHT];

void print_maze() {
    int x, y;

    for(x = 0; x < WIDTH; x++) {
        for(y = 0; y < HEIGHT; y++)
            putchar(maze[x][y] == 0 ? '#' : ' ');
        putchar('\n');
    }
}

Point random_neighbor(Point p) {
    Point neighbors[4];

    neighbors[0] = (Point){ p.x - 2, p.y };
    neighbors[1] = (Point){ p.x + 2, p.y };
    neighbors[2] = (Point){ p.x, p.y - 2 };
    neighbors[3] = (Point){ p.x, p.y + 2 };

    for(int i = 0; i < 4; i++)
        if(maze[neighbors[i].x][neighbors[i].y] == 0)
            return neighbors[i];

    return (Point){-1, -1};
}

void generate_maze(Point start) {
    Point stack[WIDTH * HEIGHT / 2];
    int top = 0;

    maze[start.x][start.y] = 1;
    stack[top++] = start;

    while(top > 0) {
        Point current = stack[--top];

        Point neighbor = random_neighbor(current);

        if(neighbor.x != -1) {
            maze[neighbor.x][neighbor.y] = 1;
            maze[current.x + (neighbor.x > current.x ? 1 : -1)][current.y] = 0;
            stack[top++] = current;
            stack[top++] = neighbor;
        }
    }
}

int main() {
    srand(time(NULL));

    for(int x = 0; x < WIDTH; x++)
        for(int y = 0; y < HEIGHT; y++)
            maze[x][y] = 0;

    Point start = (Point){ rand() % WIDTH, rand() % HEIGHT };

    generate_maze(start);

    printf("A maze, as deep as the Capulets' hate,\n");
    printf("And wide as Montagues' fear,\n");
    printf("Wrought by the hand of destiny and chance,\n");
    printf("Where Romeo and Juliet once did dance:\n\n");

    print_maze();

    return 0;
}