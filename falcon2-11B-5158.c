//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} Point;

int maze_width = 20;
int maze_height = 20;

void generate_maze(int width, int height, Point* start, Point* end) {
    int i, j;
    Point current = *start;
    int visited[width * height];
    memset(visited, 0, sizeof(visited));
    
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            visited[i * width + j] = 0;
        }
    }
    
    visited[current.y * width + current.x] = 1;
    
    while (1) {
        Point next = {0, 0};
        int x, y;
        
        for (x = -1; x <= 1; x++) {
            for (y = -1; y <= 1; y++) {
                if (x == 0 && y == 0)
                    continue;
                
                if (x == 0 && y == -1) {
                    next.x = current.x + 1;
                    next.y = current.y;
                } else if (x == 0 && y == 1) {
                    next.x = current.x - 1;
                    next.y = current.y;
                } else if (x == 1 && y == 0) {
                    next.x = current.x;
                    next.y = current.y + 1;
                } else if (x == -1 && y == 0) {
                    next.x = current.x;
                    next.y = current.y - 1;
                } else if (x == 1 && y == -1) {
                    next.x = current.x + 1;
                    next.y = current.y - 1;
                } else if (x == -1 && y == 1) {
                    next.x = current.x - 1;
                    next.y = current.y + 1;
                }
                
                if (next.x >= 0 && next.x < maze_width && next.y >= 0 && next.y < maze_height &&!visited[next.y * maze_width + next.x]) {
                    visited[next.y * maze_width + next.x] = 1;
                    current = next;
                }
            }
        }
        
        if (current.x == end->x && current.y == end->y)
            break;
    }
}

int main() {
    srand(time(NULL));
    
    Point start = {1, 1};
    Point end = {maze_width - 2, maze_height - 2};
    
    generate_maze(maze_width, maze_height, &start, &end);
    
    printf("Maze generated.\n");
    
    return 0;
}