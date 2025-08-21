//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point* stack;
    int top;
    int maxSize;
} Stack;

void initStack(Stack* s, int size) {
    s->stack = (Point*)malloc(size * sizeof(Point));
    s->top = -1;
    s->maxSize = size;
}

void push(Stack* s, Point p) {
    if (s->top < s->maxSize - 1)
        s->stack[++(s->top)] = p;
}

Point pop(Stack* s) {
    return s->stack[(s->top)--];
}

int isEmpty(Stack* s) {
    return s->top == -1;
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

void generateMaze(char maze[HEIGHT][WIDTH], int startX, int startY) {
    Stack stack;
    initStack(&stack, WIDTH * HEIGHT);

    maze[startY][startX] = PATH;
    push(&stack, (Point){startX, startY});

    int directions[4][2] = { {1, 0}, {0, 1}, {-1, 0}, {0, -1} }; // Right, Down, Left, Up

    while (!isEmpty(&stack)) {
        Point current = pop(&stack);
        int x = current.x;
        int y = current.y;

        int dirCount = 0;
        Point next[4];

        // Check possible directions
        for (int i = 0; i < 4; i++) {
            int nx = x + directions[i][0] * 2;
            int ny = y + directions[i][1] * 2;

            if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && maze[ny][nx] == WALL) {
                next[dirCount++] = (Point){nx, ny};
            }
        }

        if (dirCount > 0) {
            push(&stack, current); // Push current point back onto the stack

            int randIndex = rand() % dirCount; // Pick a random direction
            Point chosen = next[randIndex];

            maze[chosen.y][chosen.x] = PATH;             // Mark the next point as a path
            maze[(y + chosen.y) / 2][(x + chosen.x) / 2] = PATH; // Knock down the wall in between

            push(&stack, chosen); // Push the chosen point onto the stack
        }
    }

    free(stack.stack);
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the maze structure
    char maze[HEIGHT][WIDTH];

    // Fill maze with walls
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }

    // Generate the maze starting from (1, 1)
    generateMaze(maze, 1, 1);

    // Print the generated maze
    printMaze(maze);

    return 0;
}