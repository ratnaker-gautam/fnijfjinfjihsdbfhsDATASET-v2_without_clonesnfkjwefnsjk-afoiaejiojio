//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Cell;

typedef struct {
    Cell* cells;
    int size;
} Stack;

void initStack(Stack* stack, int size) {
    stack->cells = (Cell*)malloc(size * sizeof(Cell));
    stack->size = 0;
}

void push(Stack* stack, Cell cell) {
    stack->cells[stack->size++] = cell;
}

Cell pop(Stack* stack) {
    return stack->cells[--stack->size];
}

int isEmpty(Stack* stack) {
    return stack->size == 0;
}

void initMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }
}

void generateMaze(char maze[HEIGHT][WIDTH], int startX, int startY) {
    int directions[4][2] = { {1, 0}, {0, 1}, {-1, 0}, {0, -1} };
    Stack stack;
    initStack(&stack, WIDTH * HEIGHT);
    
    maze[startY][startX] = PATH;
    push(&stack, (Cell){startX, startY});

    while (!isEmpty(&stack)) {
        Cell current = pop(&stack);
        int x = current.x, y = current.y;

        // Shuffle directions
        for (int i = 0; i < 4; i++) {
            int randIndex = rand() % 4;
            int tempX = directions[i][0];
            int tempY = directions[i][1];
            directions[i][0] = directions[randIndex][0];
            directions[i][1] = directions[randIndex][1];
            directions[randIndex][0] = tempX;
            directions[randIndex][1] = tempY;
        }

        for (int i = 0; i < 4; i++) {
            int dirX = directions[i][0];
            int dirY = directions[i][1];
            int newX = x + dirX * 2;
            int newY = y + dirY * 2;

            if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && maze[newY][newX] == WALL) {
                maze[newY][newX] = PATH;
                maze[y + dirY][x + dirX] = PATH;
                push(&stack, (Cell){newX, newY});
            }
        }
    }

    free(stack.cells);
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    printf("\nYour Maze:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char maze[HEIGHT][WIDTH];

    initMaze(maze);
    generateMaze(maze, 1, 1); // Starting point
    printMaze(maze);

    return 0;
}