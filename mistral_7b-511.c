//MISTRAL-7B DATASET v1.0 Category: Pathfinding algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <math.h>
#define WIDTH 10
#define HEIGHT 10
typedef struct {
    int x, y;
} Point;
Point grid[WIDTH][HEIGHT];
bool visited[WIDTH][HEIGHT];
Point start, end;
float dream_level = 0.0f;
void init_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            visited[i][j] = false;
        }
    }
    start = (Point){.x = 0, .y = 0};
    end = (Point){.x = WIDTH - 1, .y = HEIGHT - 1};
}
void print_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", visited[i][j] ? '#' : '.');
        }
        printf("\n");
    }
}
bool is_valid_move(Point current, Point next) {
    return next.x >= 0 && next.x < WIDTH && next.y >= 0 && next.y < HEIGHT && !visited[next.x][next.y];
}
bool dream_pathfinding(Point current, Point goal) {
    if (current.x == goal.x && current.y == goal.y) {
        return true;
    }
    visited[current.x][current.y] = true;
    dream_level += 0.1f;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue;
            Point next = (Point){.x = current.x + dx, .y = current.y + dy};
            if (is_valid_move(current, next) && dream_pathfinding(next, goal)) {
                visited[goal.x][goal.y] = true;
                return true;
            }
        }
    }
    visited[current.x][current.y] = false;
    dream_level -= 0.1f;
    return false;
}
int main() {
    srand(time(NULL));
    init_grid();
    print_grid();
    Point random_goal = (Point){.x = rand() % WIDTH, .y = rand() % HEIGHT};
    dream_pathfinding(start, random_goal);
    print_grid();
    printf("Dream level: %.2f\n", dream_level);
    return 0;
}