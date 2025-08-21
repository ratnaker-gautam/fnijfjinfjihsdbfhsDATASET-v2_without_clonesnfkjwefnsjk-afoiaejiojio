//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int x;
    int y;
} Coord;

bool maze[100][100]; // Initialize maze grid with all walls

int bfs(Coord start, Coord end) {
    int visited[100][100];
    int queue[100][100];
    bool found = false;

    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            visited[i][j] = false;
            queue[i][j] = 0;
        }
    }

    queue[start.x][start.y] = 1;

    while (!found) {
        int i = queue[start.x][start.y];

        if (i == 0) {
            found = true;
            break;
        }

        Coord current = (Coord) { start.x, start.y };

        if (current.x < 0 || current.x >= 100 || current.y < 0 || current.y >= 100 || maze[current.x][current.y]) {
            continue;
        }

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (dx == 0 && dy == 0) {
                    continue;
                }

                Coord next = (Coord) { current.x + dx, current.y + dy };

                if (!visited[next.x][next.y]) {
                    visited[next.x][next.y] = true;
                    queue[next.x][next.y] = queue[current.x][current.y] + 1;

                    if (next.x == end.x && next.y == end.y) {
                        return queue[next.x][next.y];
                    }
                }
            }
        }

        queue[current.x][current.y] = 0;
        start.x = current.x;
        start.y = current.y;
    }

    return -1;
}

int main() {
    Coord start = (Coord) { 0, 0 };
    Coord end = (Coord) { 99, 99 };

    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            maze[i][j] = true;
        }
    }

    maze[0][0] = false;
    maze[99][99] = false;

    int shortest_path = bfs(start, end);

    if (shortest_path!= -1) {
        printf("The shortest path from (%d, %d) to (%d, %d) is %d steps.\n", start.x, start.y, end.x, end.y, shortest_path);
    } else {
        printf("No path exists.\n");
    }

    return 0;
}