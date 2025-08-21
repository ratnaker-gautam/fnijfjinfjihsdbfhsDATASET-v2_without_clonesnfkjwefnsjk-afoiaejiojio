//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL '█'
#define PATH ' '

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position *stack;
    int top;
    int max_size;
} Stack;

void init_stack(Stack *s, int max_size) {
    s->stack = (Position *)malloc(max_size * sizeof(Position));
    s->top = -1;
    s->max_size = max_size;
}

void push(Stack *s, Position p) {
    if (s->top < s->max_size - 1) {
        s->stack[++(s->top)] = p;
    }
}

Position pop(Stack *s) {
    if (s->top >= 0) {
        return s->stack[(s->top)--];
    }
    return (Position){-1, -1};
}

int is_empty(Stack *s) {
    return s->top == -1;
}

void free_stack(Stack *s) {
    free(s->stack);
}

void print_maze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void generate_maze(char maze[HEIGHT][WIDTH]) {
    int visited[HEIGHT][WIDTH] = {0};
    Stack stack;
    init_stack(&stack, WIDTH * HEIGHT);
    
    int start_x = 1, start_y = 1;
    maze[start_y][start_x] = PATH;
    Position current = {start_x, start_y};

    push(&stack, current);
    visited[start_y][start_x] = 1;

    int directions[4][2] = {{0, 2}, {2, 0}, {0, -2}, {-2, 0}}; // down, right, up, left

    while (!is_empty(&stack)) {
        int found = 0;

        for (int i = 0; i < 4; i++) {
            int dir = rand() % 4; // randomize direction order
            int new_x = current.x + directions[dir][0];
            int new_y = current.y + directions[dir][1];

            if (new_x > 0 && new_x < WIDTH && new_y > 0 && new_y < HEIGHT && !visited[new_y][new_x]) {
                maze[new_y][new_x] = PATH; // carve out the path
                maze[current.y + (new_y - current.y) / 2][current.x + (new_x - current.x) / 2] = PATH; // break wall
                current = (Position){new_x, new_y};
                push(&stack, current);
                visited[new_y][new_x] = 1;
                found = 1;
                break;
            }
        }

        if (!found) {
            current = pop(&stack);
        }
    }

    free_stack(&stack);
}

int main() {
    srand(time(NULL));

    char maze[HEIGHT][WIDTH];
    
    // Initialize the maze boundaries with walls
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL;
            } else {
                maze[i][j] = PATH;
            }
        }
    }

    generate_maze(maze);
    print_maze(maze);

    return 0;
}