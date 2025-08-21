//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROWS 20
#define COLS 20

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point topLeft;
    Point topRight;
    Point bottomLeft;
    Point bottomRight;
} Quadrant;

void init(Quadrant *q) {
    q->topLeft.x = 0;
    q->topLeft.y = 0;
    q->topRight.x = COLS - 1;
    q->topRight.y = 0;
    q->bottomLeft.x = 0;
    q->bottomLeft.y = ROWS - 1;
    q->bottomRight.x = COLS - 1;
    q->bottomRight.y = ROWS - 1;
}

void drawLine(Quadrant *q, Point start, Point end) {
    int x = end.x - start.x;
    int y = end.y - start.y;

    int dx = abs(x);
    int dy = abs(y);
    int sx = x < 0? -1 : 1;
    int sy = y < 0? -1 : 1;

    int x0 = start.x;
    int y0 = start.y;

    for (int i = 0; i < dy; i++) {
        int x1 = x0;
        int y1 = y0;

        for (int j = 0; j < dx; j++) {
            if (q->topLeft.x == x1) {
                q->topLeft.y = y0 + i;
            }
            if (q->topRight.x == x1) {
                q->topRight.y = y0 + i;
            }
            if (q->bottomLeft.x == x1) {
                q->bottomLeft.y = y0 + i;
            }
            if (q->bottomRight.x == x1) {
                q->bottomRight.y = y0 + i;
            }

            x0 += sx;
            y0 += sy;
        }
    }
}

void generatePixelArt(Quadrant *q) {
    init(q);
    drawLine(q, q->topLeft, q->topRight);
    drawLine(q, q->topRight, q->bottomRight);
    drawLine(q, q->bottomRight, q->bottomLeft);
    drawLine(q, q->bottomLeft, q->topLeft);
}

int main() {
    Quadrant q;
    generatePixelArt(&q);
    return 0;
}