//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROW 10
#define COL 10

// A structure to represent a cell in maze
typedef struct {
    int x, y;
} Cell;

// A structure to represent a point in the maze
typedef struct {
    Cell *cells;
    int front, rear, size;
} Queue;

// A stack to hold the path
typedef struct {
    Cell *cells;
    int top;
    int capacity;
} Stack;

// Function prototypes
Queue* createQueue(int capacity);
bool isEmptyQueue(Queue* q);
void enqueue(Queue* q, Cell cell);
Cell dequeue(Queue* q);
void freeQueue(Queue* q);

Stack* createStack(int capacity);
void push(Stack* stack, Cell cell);
Cell pop(Stack* stack);
bool isEmptyStack(Stack* stack);
void printStack(Stack* stack);
void freeStack(Stack* stack);

// Function prototypes for pathfinding
void printMaze(char maze[ROW][COL]);
bool isSafe(int row, int col, char maze[ROW][COL], bool visited[ROW][COL]);
void findPath(char maze[ROW][COL], Cell start, Cell end);

int main() {
    char maze[ROW][COL] = {
        {'S', '0', '0', '1', '0', '0', '1', '0', '0', 'E'},
        {'1', '1', '0', '1', '0', '1', '1', '0', '1', '1'},
        {'0', '0', '0', '0', '0', '0', '0', '0', '0', '0'},
        {'0', '1', '1', '1', '1', '1', '1', '1', '1', '1'},
        {'0', '0', '0', '0', '0', '1', '0', '0', '0', '0'},
        {'1', '1', '1', '1', '0', '1', '1', '1', '1', '1'},
        {'0', '0', '0', '0', '0', '0', '0', '0', '0', '0'},
        {'1', '1', '1', '1', '1', '1', '1', '1', '1', '1'},
        {'0', '0', '0', '0', '0', '0', '0', '0', '0', '0'},
        {'0', '1', '1', '1', '1', '1', '1', '1', '1', '1'}
    };
    
    Cell start = {0, 0}; // Starting point 'S'
    Cell end = {0, 9};   // Ending point 'E'

    printf("Maze:\n");
    printMaze(maze);
    
    findPath(maze, start, end);

    return 0;
}

void printMaze(char maze[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

bool isSafe(int row, int col, char maze[ROW][COL], bool visited[ROW][COL]) {
    return (row >= 0) && (row < ROW) &&
           (col >= 0) && (col < COL) &&
           (maze[row][col] == '0' || maze[row][col] == 'E') &&
           (!visited[row][col]);
}

Queue* createQueue(int capacity) {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->cells = (Cell*)malloc(capacity * sizeof(Cell));
    queue->size = capacity;
    queue->front = queue->rear = 0;
    return queue;
}

bool isEmptyQueue(Queue* q) {
    return q->front == q->rear;
}

void enqueue(Queue* q, Cell cell) {
    if (q->rear < q->size) {
        q->cells[q->rear++] = cell;
    }
}

Cell dequeue(Queue* q) {
    return q->cells[q->front++];
}

void freeQueue(Queue* q) {
    free(q->cells);
    free(q);
}

Stack* createStack(int capacity) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->cells = (Cell*)malloc(capacity * sizeof(Cell));
    stack->top = -1;
    stack->capacity = capacity;
    return stack;
}

void push(Stack* stack, Cell cell) {
    if (stack->top < stack->capacity - 1) {
        stack->cells[++stack->top] = cell;
    }
}

Cell pop(Stack* stack) {
    return stack->cells[stack->top--];
}

bool isEmptyStack(Stack* stack) {
    return stack->top == -1;
}

void printStack(Stack* stack) {
    printf("Path: ");
    for (int i = 0; i <= stack->top; i++) {
        printf("(%d, %d) ", stack->cells[i].x, stack->cells[i].y);
    }
    printf("\n");
}

void freeStack(Stack* stack) {
    free(stack->cells);
    free(stack);
}

void findPath(char maze[ROW][COL], Cell start, Cell end) {
    Queue* q = createQueue(ROW * COL);
    Stack* stack = createStack(ROW * COL);
    
    bool visited[ROW][COL] = { false };
    enqueue(q, start);
    visited[start.x][start.y] = true;
    
    while (!isEmptyQueue(q)) {
        Cell current = dequeue(q);
        push(stack, current);

        if (current.x == end.x && current.y == end.y) {
            printStack(stack);
            freeQueue(q);
            freeStack(stack);
            return;
        }

        int rowDir[] = {-1, 1, 0, 0}; // Up, Down
        int colDir[] = {0, 0, -1, 1}; // Left, Right

        for (int i = 0; i < 4; i++) {
            int newRow = current.x + rowDir[i];
            int newCol = current.y + colDir[i];
            if (isSafe(newRow, newCol, maze, visited)) {
                visited[newRow][newCol] = true;
                Cell nextCell = {newRow, newCol};
                enqueue(q, nextCell);
            }
        }
    }
    
    printf("No path found!\n");
    freeQueue(q);
    freeStack(stack);
}