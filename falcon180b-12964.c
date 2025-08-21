//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void drawLine(int x1, int y1, int x2, int y2, char *image) {
    int dx = abs(x2 - x1);
    int sx = x1 < x2? 1 : -1;
    int dy = abs(y2 - y1);
    int sy = y1 < y2? 1 : -1;
    int err = dx - dy;

    while (1) {
        int pixel = 0;
        int x = x1;
        int y = y1;

        if (x >= 0 && x < 100 && y >= 0 && y < 100) {
            pixel = image[y * 100 + x];
        }

        if (x == x2 && y == y2) {
            break;
        }

        image[y * 100 + x] = pixel | 0xff000000;

        int e2 = err;

        if (e2 > -dx) {
            err -= dy;
            x += sx;
        } else {
            err += dx;
            y += sy;
        }
    }
}

void drawRect(int x1, int y1, int x2, int y2, char *image) {
    drawLine(x1, y1, x2, y1, image);
    drawLine(x2, y1, x2, y2, image);
    drawLine(x1, y2, x2, y2, image);
    drawLine(x1, y1, x1, y2, image);
}

void drawCircle(int x, int y, int radius, char *image) {
    int x1 = x - radius;
    int y1 = y - radius;
    int x2 = x + radius;
    int y2 = y + radius;

    for (int i = x1; i <= x2; i++) {
        for (int j = y1; j <= y2; j++) {
            int dist = sqrt(pow(i - x, 2) + pow(j - y, 2));

            if (dist <= radius) {
                image[j * 100 + i] = 0xff000000;
            }
        }
    }
}

int main() {
    char image[10000];
    memset(image, 0, 10000);

    drawRect(0, 0, 99, 99, image);
    drawCircle(50, 50, 30, image);

    FILE *fp = fopen("image.bmp", "wb");
    fwrite(image, 10000, 1, fp);
    fclose(fp);

    return 0;
}