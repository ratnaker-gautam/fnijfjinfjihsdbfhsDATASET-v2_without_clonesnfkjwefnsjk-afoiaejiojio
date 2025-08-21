//Code Llama-13B DATASET v1.0 Category: Pathfinding algorithms ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position start;
    Position end;
    int visited[MAP_HEIGHT][MAP_WIDTH];
    int dist[MAP_HEIGHT][MAP_WIDTH];
} PathfindingState;

void print_map(int map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%d ", map[i][j]);
        }
        printf("\n");
    }
}

void init_map(int map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = 0;
        }
    }
}

void init_state(PathfindingState *state, Position start, Position end) {
    state->start = start;
    state->end = end;
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            state->visited[i][j] = 0;
            state->dist[i][j] = -1;
        }
    }
    state->visited[start.x][start.y] = 1;
    state->dist[start.x][start.y] = 0;
}

int find_path(PathfindingState *state) {
    Position current = state->start;
    while (current.x != state->end.x || current.y != state->end.y) {
        int min_dist = -1;
        int min_dist_x = -1;
        int min_dist_y = -1;
        for (int i = 0; i < MAP_HEIGHT; i++) {
            for (int j = 0; j < MAP_WIDTH; j++) {
                if (state->visited[i][j] == 0 && state->dist[i][j] > 0) {
                    if (min_dist == -1 || state->dist[i][j] < min_dist) {
                        min_dist = state->dist[i][j];
                        min_dist_x = i;
                        min_dist_y = j;
                    }
                }
            }
        }
        if (min_dist_x == -1 || min_dist_y == -1) {
            return 0;
        }
        current.x = min_dist_x;
        current.y = min_dist_y;
        state->visited[current.x][current.y] = 1;
    }
    return 1;
}

int main() {
    int map[MAP_HEIGHT][MAP_WIDTH];
    init_map(map);
    Position start = {0, 0};
    Position end = {MAP_HEIGHT - 1, MAP_WIDTH - 1};
    PathfindingState state;
    init_state(&state, start, end);
    if (find_path(&state)) {
        print_map(map);
    } else {
        printf("No path found\n");
    }
    return 0;
}