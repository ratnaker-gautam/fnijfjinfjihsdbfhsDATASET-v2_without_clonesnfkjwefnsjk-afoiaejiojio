//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Leonardo's celestial maze generator, inspired by the stars
#define WIDTH 31
#define HEIGHT 21
#define CELL_SIZE 3

typedef struct {
    int x, y;
} point;

char maze[HEIGHT][WIDTH];
point stack[WIDTH * HEIGHT / 2];
int top = 0;

void print_maze() {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x] == '#' ? '#' : ' ');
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

void go_up(point *p) {
    if (p->y > 0 && maze[p->y - 1][p->x] != '#') {
        p->y--;
    }
}

void go_down(point *p) {
    if (p->y < HEIGHT - 1 && maze[p->y + 1][p->x] != '#') {
        p->y++;
    }
}

void go_left(point *p) {
    if (p->x > 0 && maze[p->y][p->x - 1] != '#') {
        p->x--;
    }
}

void go_right(point *p) {
    if (p->x < WIDTH - 1 && maze[p->y][p->x + 1] != '#') {
        p->x++;
    }
}

void randomize_maze() {
    point current = {0, 0};
    int dx[4] = {-1, 1, 1, -1};
    int dy[4] = {-1, -1, 1, 1};

    srand(time(NULL));

    maze[current.y][current.x] = '#';

    while (top < WIDTH * HEIGHT / 2) {
        point next;

        do {
            next.x = current.x + dx[rand() % 4];
            next.y = current.y + dy[rand() % 4];
        } while (next.x < 0 || next.x >= WIDTH || next.y < 0 || next.y >= HEIGHT);

        if (maze[next.y][next.x] == ' ') {
            maze[next.y][next.x] = '#';
            push(current);
            current = next;
        }
    }
}

int main() {
    randomize_maze();
    print_maze();

    point traveler = {0, 0};

    while (traveler.x >= 0 && traveler.x < WIDTH && traveler.y >= 0 && traveler.y < HEIGHT) {
        if (maze[traveler.y][traveler.x] == ' ') {
            go_right(&traveler);
        } else {
            go_left(&traveler);
        }

        maze[traveler.y][traveler.x] = ' ';
        print_maze();
        fflush(stdout);
        usleep(CELL_SIZE * 1000);
    }

    printf("\nLeonardo's maze traversed successfully!\n");

    return 0;
}