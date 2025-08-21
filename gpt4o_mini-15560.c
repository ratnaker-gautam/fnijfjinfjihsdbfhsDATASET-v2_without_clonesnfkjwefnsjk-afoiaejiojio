//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point *points;
    size_t size;
    size_t capacity;
} Stack;

void initStack(Stack *stack, size_t capacity) {
    stack->points = (Point *)malloc(capacity * sizeof(Point));
    stack->size = 0;
    stack->capacity = capacity;
}

void push(Stack *stack, Point point) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->points = (Point *)realloc(stack->points, stack->capacity * sizeof(Point));
    }
    stack->points[stack->size++] = point;
}

Point pop(Stack *stack) {
    return stack->points[--stack->size];
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

void generateMaze(char maze[HEIGHT][WIDTH], int startX, int startY) {
    Stack stack;
    initStack(&stack, 10);
    
    maze[startY][startX] = PATH;
    push(&stack, (Point){startX, startY});
    
    while (!isEmpty(&stack)) {
        Point current = pop(&stack);
        int dx[4] = {0, 1, 0, -1};
        int dy[4] = {-1, 0, 1, 0};

        // Shuffle the direction array for randomness
        for (int i = 0; i < 4; i++) {
            int j = rand() % 4;
            int tempX = dx[i];
            int tempY = dy[i];
            dx[i] = dx[j];
            dy[i] = dy[j];
            dx[j] = tempX;
            dy[j] = tempY;
        }

        for (int i = 0; i < 4; i++) {
            int nx = current.x + dx[i] * 2;
            int ny = current.y + dy[i] * 2;

            if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && maze[ny][nx] == WALL) {
                maze[ny][nx] = PATH;
                maze[current.y + dy[i]][current.x + dx[i]] = PATH;
                push(&stack, (Point){nx, ny});
            }
        }
    }
    free(stack.points);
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

    // Initialize maze with walls
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = WALL;
            }
        }
    }

    // Generate the maze
    generateMaze(maze, 1, 1);
    
    // Print the maze
    printMaze(maze);
    
    return 0;
}