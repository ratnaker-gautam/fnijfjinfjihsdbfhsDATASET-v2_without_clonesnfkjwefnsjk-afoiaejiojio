//LLAMA2-13B DATASET v1.0 Category: Database querying ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define N 10

struct point {
    int x;
    int y;
};

struct line {
    struct point start;
    struct point end;
};

struct rectangle {
    int x1, y1, x2, y2;
};

int main() {
    struct rectangle rect[N];
    struct line line[N];
    int i, j;

    // Initialize rectangles
    for (i = 0; i < N; i++) {
        rect[i].x1 = i * 20;
        rect[i].y1 = i * 10;
        rect[i].x2 = rect[i].x1 + 10;
        rect[i].y2 = rect[i].y1 + 10;
    }

    // Initialize lines
    for (j = 0; j < N; j++) {
        line[j].start.x = j * 20;
        line[j].start.y = j * 10;
        line[j].end.x = line[j].start.x + 10;
        line[j].end.y = line[j].start.y + 10;
    }

    // Query the rectangles
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (((rect[i].x1 <= line[j].start.x) && (rect[i].x2 >= line[j].end.x))
                    && ((rect[i].y1 <= line[j].start.y) && (rect[i].y2 >= line[j].end.y))) {
                printf("Rectangle %d intersects Line %d\n", i, j);
            }
        }
    }

    return 0;
}