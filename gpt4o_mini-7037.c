//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define EMPTY ' '
#define WALL '#'
#define START 'S'
#define END 'E'

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point *data;
    int size;
    int capacity;
} Stack;

void initStack(Stack *stack, int initialCapacity) {
    stack->data = malloc(initialCapacity * sizeof(Point));
    stack->size = 0;
    stack->capacity = initialCapacity;
}

void push(Stack *stack, Point p) {
    if (stack->size >= stack->capacity) {
        stack->capacity *= 2;
        stack->data = realloc(stack->data, stack->capacity * sizeof(Point));
    }
    stack->data[stack->size++] = p;
}

Point pop(Stack *stack) {
    return stack->data[--stack->size];
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

void freeStack(Stack *stack) {
    free(stack->data);
}

void initMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = EMPTY;
            }
        }
    }
}

void carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    int dx[4] = { 2, 0, -2, 0 };
    int dy[4] = { 0, 2, 0, -2 };
    Stack stack;
    initStack(&stack, 100);
    push(&stack, (Point){ x, y });

    while (!isEmpty(&stack)) {
        Point current = pop(&stack);
        int xx = current.x;
        int yy = current.y;

        if (xx > 0 && yy > 0 && xx < WIDTH - 1 && yy < HEIGHT - 1) {
            maze[yy][xx] = EMPTY;

            int directions[4] = {0, 1, 2, 3};
            // Shuffle directions to create a random maze
            for (int i = 0; i < 4; i++) {
                int j = rand() % 4;
                int temp = directions[i];
                directions[i] = directions[j];
                directions[j] = temp;
            }

            for (int i = 0; i < 4; i++) {
                int dir = directions[i];
                int nx = xx + dx[dir];
                int ny = yy + dy[dir];
                if (maze[ny][nx] == EMPTY) continue;

                // Carve a path between current and next cell
                maze[yy + dy[dir] / 2][xx + dx[dir] / 2] = EMPTY;
                push(&stack, (Point){nx, ny});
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
    initMaze(maze);
    
    int startX = 1, startY = 1;
    carvePath(maze, startX, startY);
    
    maze[startY][startX] = START; // Entrance
    maze[HEIGHT - 2][WIDTH - 2] = END; // Exit
    
    printMaze(maze);
    return 0;
}