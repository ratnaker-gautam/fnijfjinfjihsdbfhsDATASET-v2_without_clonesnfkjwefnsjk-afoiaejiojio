//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int x;
    int y;
} Coord;

typedef struct {
    int grid[20][20];
    Coord start;
    Coord goal;
    Coord current;
    bool visited[20][20];
} Map;

void printMap(const Map* map) {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            if (map->visited[i][j]) {
                printf("*");
            } else if (map->grid[i][j] == 1) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void printPath(const Map* map, const Coord* path) {
    printf("Path: ");
    for (int i = 0; i < 20; i++) {
        printf("%d ", path[i].x);
    }
    printf("\n");
}

bool isValid(const Map* map, int x, int y) {
    return x >= 0 && x < 20 && y >= 0 && y < 20 &&!map->visited[x][y];
}

bool isObstacle(const Map* map, int x, int y) {
    return map->grid[x][y] == 1;
}

Coord findNext(const Map* map, const Coord* path, int i, int j) {
    int minDist = 10000;
    Coord next = {-1, -1};

    for (int x = i - 1; x <= i + 1; x++) {
        for (int y = j - 1; y <= j + 1; y++) {
            if (!isValid(map, x, y) || isObstacle(map, x, y)) {
                continue;
            }

            int dist = abs(x - path[i].x) + abs(y - path[i].y);
            if (dist < minDist) {
                minDist = dist;
                next.x = x;
                next.y = y;
            }
        }
    }

    return next;
}

void solve(Map* map) {
    map->visited[map->start.x][map->start.y] = true;
    map->current = map->start;
    int i = map->start.x;
    int j = map->start.y;

    while (i!= map->goal.x || j!= map->goal.y) {
        Coord next = findNext(map, &map->current, i, j);
        if (next.x == -1 || next.y == -1) {
            printf("No path found.\n");
            return;
        }

        map->visited[next.x][next.y] = true;
        map->current = next;
        i = next.x;
        j = next.y;
    }

    printf("Path found.\n");
    printf("Path: ");
    printPath(map, &map->current);
    printf("\n");
}

int main() {
    Map map;
    map.start.x = 0;
    map.start.y = 0;
    map.goal.x = 19;
    map.goal.y = 19;

    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            map.grid[i][j] = rand() % 2 + 1;
        }
    }

    printf("Initial map:\n");
    printMap(&map);

    solve(&map);

    return 0;
}