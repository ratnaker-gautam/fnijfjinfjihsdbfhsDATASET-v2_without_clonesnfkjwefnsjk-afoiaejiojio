//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL '#'
#define PATH ' '

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position *positions;
    int size;
    int capacity;
} Stack;

// Function declarations
void initStack(Stack *stack, int capacity);
void push(Stack *stack, Position pos);
Position pop(Stack *stack);
int isEmpty(Stack *stack);
void generateMaze(char maze[HEIGHT][WIDTH]);
void carveMaze(char maze[HEIGHT][WIDTH], int x, int y, Stack *stack);
void printMaze(char maze[HEIGHT][WIDTH]);

int main() {
    char maze[HEIGHT][WIDTH];
    srand(time(NULL)); // Seed the random number generator

    // Initialize the maze with walls
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = PATH;
            }
        }
    }

    // Generate the maze
    generateMaze(maze);

    // Print the maze
    printMaze(maze);

    return 0;
}

void initStack(Stack *stack, int capacity) {
    stack->positions = malloc(capacity * sizeof(Position));
    stack->size = 0;
    stack->capacity = capacity;
}

void push(Stack *stack, Position pos) {
    if (stack->size < stack->capacity) {
        stack->positions[stack->size++] = pos;
    }
}

Position pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->positions[--stack->size];
    }
    return (Position){-1, -1}; // Return an invalid position if stack is empty
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

void generateMaze(char maze[HEIGHT][WIDTH]) {
    Stack stack;
    initStack(&stack, WIDTH * HEIGHT);
    
    Position start = {1, 1};
    carveMaze(maze, start.x, start.y, &stack);
    
    free(stack.positions);
}

void carveMaze(char maze[HEIGHT][WIDTH], int x, int y, Stack *stack) {
    int directions[4][2] = {
        { 0, 2}, // Down
        { 2, 0}, // Right
        { 0, -2}, // Up
        {-2, 0}  // Left
    };

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp[2] = {directions[i][0], directions[i][1]};
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp[0];
        directions[j][1] = temp[1];
    }

    // Carve the maze
    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && maze[newY][newX] == PATH) {
            maze[y + (directions[i][1] / 2)][x + (directions[i][0] / 2)] = PATH; // Carve the wall
            carveMaze(maze, newX, newY, stack);
        }
    }
    
    push(stack, (Position){x, y});
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}