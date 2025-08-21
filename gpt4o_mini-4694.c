//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position *stack;
    int top;
    int maxSize;
} Stack;

void initStack(Stack *s, int size) {
    s->stack = (Position *)malloc(sizeof(Position) * size);
    s->top = -1;
    s->maxSize = size;
}

void push(Stack *s, Position pos) {
    if (s->top < s->maxSize - 1) {
        s->stack[++s->top] = pos;
    }
}

Position pop(Stack *s) {
    return s->stack[s->top--];
}

int isStackEmpty(Stack *s) {
    return s->top == -1;
}

void freeStack(Stack *s) {
    free(s->stack);
}

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = PATH;
            }
        }
    }
}

void generateMaze(char maze[HEIGHT][WIDTH]) {
    Stack stack;
    initStack(&stack, WIDTH * HEIGHT);

    int startX = 1, startY = 1;
    maze[startY][startX] = PATH;

    push(&stack, (Position){startX, startY});

    while (!isStackEmpty(&stack)) {
        Position current = pop(&stack);
        int x = current.x;
        int y = current.y;

        int directions[4][2] = {
            { 2, 0 },
            { -2, 0 },
            { 0, 2 },
            { 0, -2 },
        };

        // Shuffle directions
        for (int d = 0; d < 4; d++) {
            int r = rand() % 4;
            int tempX = directions[d][0];
            int tempY = directions[d][1];
            directions[d][0] = directions[r][0];
            directions[d][1] = directions[r][1];
            directions[r][0] = tempX;
            directions[r][1] = tempY;
        }

        for (int i = 0; i < 4; i++) {
            int nx = x + directions[i][0];
            int ny = y + directions[i][1];

            if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && maze[ny][nx] == PATH) {
                continue;
            }

            if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT) {
                maze[y + directions[i][1] / 2][x + directions[i][0] / 2] = PATH;
                maze[ny][nx] = PATH;
                push(&stack, (Position){nx, ny});
            }
        }
    }

    freeStack(&stack);
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    
    char maze[HEIGHT][WIDTH];
    initializeMaze(maze);
    generateMaze(maze);
    printMaze(maze);

    return 0;
}