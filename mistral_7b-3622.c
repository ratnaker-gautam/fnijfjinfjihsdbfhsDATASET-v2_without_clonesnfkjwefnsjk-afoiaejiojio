//MISTRAL-7B DATASET v1.0 Category: Fractal Generation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define WIDTH 640
#define HEIGHT 640
#define MAX_ITERATIONS 1000

typedef struct {
    int x, y;
} point;

void midpoint_circle(point center, double radius, int *buffer, int width, int height) {
    point current, next;
    double x_error = 0, y_error = radius;
    int direction_x = 1, direction_y = -1;

    buffer[center.x + (height - center.y) * width] = 1;

    while (x_error < y_error) {
        x_error += 0.31;
        y_error += (x_error - y_error) / 2.0;

        next.x = center.x + x_error;
        next.y = center.y + y_error;

        if (next.x < 0 || next.x >= width || next.y < 0 || next.y >= height)
            continue;

        buffer[next.x + next.y * width] = 1;

        current = next;
    }

    if (y_error < 0)
        direction_y *= -1;

    while (y_error < x_error) {
        y_error += 0.31;
        x_error += (y_error - x_error) / 2.0;

        next.x = current.x + x_error;
        next.y = current.y + y_error;

        if (next.x < 0 || next.x >= width || next.y < 0 || next.y >= height)
            continue;

        buffer[next.x + next.y * width] = 1;

        current = next;
    }
}

int main() {
    int *buffer;
    point center;

    buffer = malloc(WIDTH * HEIGHT * sizeof(int));

    if (buffer == NULL) {
        printf("Error: Unable to allocate memory for buffer.\n");
        return 1;
    }

    center.x = WIDTH / 2;
    center.y = HEIGHT / 2;

    midpoint_circle(center, sqrt(WIDTH * WIDTH / 2 + HEIGHT * HEIGHT / 2), buffer, WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (buffer[x + y * WIDTH] != 1) {
                printf("%d,%d\n", x, y);
                break;
            }
        }
    }

    free(buffer);

    return 0;
}