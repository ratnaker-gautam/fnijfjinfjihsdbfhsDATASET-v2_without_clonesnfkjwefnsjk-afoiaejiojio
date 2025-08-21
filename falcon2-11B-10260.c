//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int x;
    int y;
} Coordinate;

Coordinate start;
Coordinate end;
Coordinate current;

bool is_valid_move(Coordinate next) {
    return next.x >= 0 && next.x < 4 && next.y >= 0 && next.y < 4;
}

void print_maze(Coordinate *coords, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (i == j)
                printf("M");
            else if (coords[i].x == j && coords[i].y == i)
                printf("O");
            else
                printf("#");
        }
        printf("\n");
    }
}

void move_to(Coordinate *coords, int x, int y) {
    current.x = x;
    current.y = y;
}

void print_coords(Coordinate *coords, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", coords[i].x);
        }
        printf("\n");
    }
}

int main() {
    int size = 4;
    Coordinate coords[size][size];
    Coordinate target = {2, 2};
    Coordinate current = {0, 0};
    Coordinate start = {1, 1};
    Coordinate end = {3, 3};

    start.x = 1;
    start.y = 1;

    end.x = 3;
    end.y = 3;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            coords[i][j].x = i;
            coords[i][j].y = j;
        }
    }

    printf("Maze:\n");
    print_maze(coords, size);
    printf("Start: %d, %d\n", start.x, start.y);
    printf("End: %d, %d\n", end.x, end.y);
    printf("Current: %d, %d\n", current.x, current.y);

    bool solved = false;
    while (!solved) {
        solved = true;
        print_coords(coords, size);
        printf("\n");
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                Coordinate next;
                next.x = coords[current.x][current.y].x + 1;
                next.y = coords[current.x][current.y].y + 1;
                if (is_valid_move(next)) {
                    if (next.x == end.x && next.y == end.y) {
                        solved = false;
                        printf("Found end at %d, %d\n", next.x, next.y);
                        end = next;
                        break;
                    } else {
                        move_to(&next, next.x, next.y);
                        printf("Moving to %d, %d\n", next.x, next.y);
                        solved = false;
                    }
                }
            }
        }
    }

    print_maze(coords, size);
    printf("Path: %d, %d -> %d, %d\n", start.x, start.y, end.x, end.y);

    return 0;
}