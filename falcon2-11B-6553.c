//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int x, y;
} Point;

bool is_valid(Point *p) {
    return p->x >= 0 && p->x < 100 && p->y >= 0 && p->y < 100;
}

Point find_nearest_valid_point(Point *start, Point *end) {
    int min_distance = 1000000;
    Point nearest_valid_point;
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            if (is_valid(&(Point){i, j})) {
                int distance = abs(i - start->x) + abs(j - start->y);
                if (distance < min_distance) {
                    min_distance = distance;
                    nearest_valid_point.x = i;
                    nearest_valid_point.y = j;
                }
            }
        }
    }
    return nearest_valid_point;
}

bool is_valid_path(Point *start, Point *end) {
    if (start->x == end->x && start->y == end->y) {
        return true;
    }
    Point nearest_valid_point = find_nearest_valid_point(start, end);
    if (is_valid(&nearest_valid_point)) {
        Point current_point = *start;
        while (current_point.x!= nearest_valid_point.x || current_point.y!= nearest_valid_point.y) {
            Point next_point;
            next_point.x = current_point.x + 1;
            next_point.y = current_point.y;
            if (is_valid(&next_point)) {
                current_point = next_point;
            } else {
                next_point.x = current_point.x;
                next_point.y = current_point.y + 1;
                if (is_valid(&next_point)) {
                    current_point = next_point;
                } else {
                    next_point.x = current_point.x - 1;
                    next_point.y = current_point.y;
                    if (is_valid(&next_point)) {
                        current_point = next_point;
                    } else {
                        next_point.x = current_point.x;
                        next_point.y = current_point.y - 1;
                        if (is_valid(&next_point)) {
                            current_point = next_point;
                        } else {
                            return false;
                        }
                    }
                }
            }
        }
        return true;
    } else {
        return false;
    }
}

int main() {
    Point start = {0, 0};
    Point end = {99, 99};
    if (is_valid_path(&start, &end)) {
        printf("There is a valid path from (%d, %d) to (%d, %d)\n", start.x, start.y, end.x, end.y);
    } else {
        printf("There is no valid path from (%d, %d) to (%d, %d)\n", start.x, start.y, end.x, end.y);
    }
    return 0;
}