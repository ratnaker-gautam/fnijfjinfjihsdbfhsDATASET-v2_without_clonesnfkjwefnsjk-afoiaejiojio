//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL '#'
#define SPACE ' '

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position *positions;
    int size;
    int capacity;
} Stack;

void initStack(Stack *stack) {
    stack->size = 0;
    stack->capacity = 100;
    stack->positions = malloc(stack->capacity * sizeof(Position));
}

void push(Stack *stack, Position pos) {
    if (stack->size >= stack->capacity) {
        stack->capacity *= 2;
        stack->positions = realloc(stack->positions, stack->capacity * sizeof(Position));
    }
    stack->positions[stack->size++] = pos;
}

Position pop(Stack *stack) {
    return stack->positions[--stack->size];
}

int isEmpty(Stack *stack) {
    return stack->size == 0;
}

int isInBounds(int x, int y) {
    return x > 0 && x < WIDTH-1 && y > 0 && y < HEIGHT-1;
}

void generateMaze(char maze[HEIGHT][WIDTH], int startX, int startY) {
    static int directions[4][2] = {
        { 0, 2 }, // Down
        { 2, 0 }, // Right
        { 0, -2 }, // Up
        { -2, 0 }  // Left
    };
    
    Stack stack;
    initStack(&stack);
    
    Position start = {startX, startY};
    push(&stack, start);
    maze[startY][startX] = SPACE;
    
    while (!isEmpty(&stack)) {
        Position current = pop(&stack);
        int randomIndex, newX, newY, nextX, nextY;

        for (int i = 0; i < 4; i++) {
            randomIndex = rand() % 4;
            newX = current.x + directions[randomIndex][0];
            newY = current.y + directions[randomIndex][1];
            nextX = current.x + directions[randomIndex][0] / 2;
            nextY = current.y + directions[randomIndex][1] / 2;

            if (isInBounds(newX, newY) && maze[newY][newX] == WALL) {
                maze[nextY][nextX] = SPACE;
                maze[newY][newX] = SPACE;
                push(&stack, (Position){newX, newY});
            }
        }
    }

    free(stack.positions);
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char maze[HEIGHT][WIDTH];
    
    // Initialize the maze with walls
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }

    // Create the maze starting from (1, 1)
    generateMaze(maze, 1, 1);
    
    // Print the cheerful maze!
    printf("🎉 Welcome to the Cheerful Maze! 🎉\n");
    printMaze(maze);
    printf("🎈 Have fun exploring! 🎈\n");

    return 0;
}