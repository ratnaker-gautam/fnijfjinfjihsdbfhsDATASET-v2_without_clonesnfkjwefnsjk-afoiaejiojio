//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 41
#define HEIGHT 21

typedef struct {
    int x, y;
} point;

int maze[HEIGHT][WIDTH];
point stack[WIDTH * HEIGHT / 2];
int top = 0;

void randomize() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = (rand() % 2);
        }
    }
    maze[0][0] = 1;
}

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                printf("%c", i == 0 || j == WIDTH - 1 ? '+' : i == HEIGHT - 1 || j == 0 ? '|' : maze[i][j] == 0 ? ' ' : '#');
            } else {
                printf("%c", maze[i][j] == 0 ? ' ' : '#');
            }
        }
        printf("\n");
    }
}

void push(point p) {
    stack[top++] = p;
}

point pop() {
    return stack[--top];
}

int is_valid(point p) {
    return p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT && maze[p.y][p.x] == 0;
}

point move(point p, int dx, int dy) {
    point np;
    np.x = p.x + dx;
    np.y = p.y + dy;
    return np;
}

void depth_first_search(point start) {
    point current = start;
    push(current);

    while (1) {
        int dx[4] = {-1, 0, 1, 0};
        int dy[4] = {0, 1, 0, -1};

        int dir = rand() % 4;
        int nx = current.x + dx[dir];
        int ny = current.y + dy[dir];

        point next = move(current, dx[dir], dy[dir]);

        if (!is_valid(next)) {
            if (top > 0) {
                current = pop();
            } else {
                break;
            }
            continue;
        }

        maze[ny][nx] = 1;
        push(next);
        current = next;
    }
}

int main() {
    srand(time(NULL));
    randomize();

    point start = {0, 0};
    depth_first_search(start);

    print_maze();

    return 0;
}