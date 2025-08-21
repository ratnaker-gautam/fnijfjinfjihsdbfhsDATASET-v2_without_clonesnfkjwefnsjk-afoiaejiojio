//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define ZOOM_FACTOR 1.05
#define COLOR_RED 0.8
#define COLOR_GREEN 0.6
#define COLOR_BLUE 0.2
#define COLOR_BLACK 0.0

struct Point {
    double x;
    double y;
    double z;
};

struct Color {
    double red;
    double green;
    double blue;
};

void fractal(struct Point point, int iterations) {
    if (iterations == MAX_ITERATIONS || pow(point.x, 2.0) + pow(point.y, 2.0) > 4.0) {
        return;
    }

    double x = point.x * point.x - point.y * point.y + point.z;
    double y = 2.0 * point.x * point.y + point.z;
    point.z = point.z * point.z + point.x;
    point.x = x;
    point.y = y;

    fractal(point, iterations + 1);
}

void render(int width, int height, struct Point camera, struct Color background, struct Color foreground) {
    FILE *file = fopen("image.ppm", "wb");

    fprintf(file, "P6\n%d %d\n%d\n", width, height, 255);

    for (int y = height - 1; y >= 0; y--) {
        for (int x = 0; x < width; x++) {
            struct Point point = { x, y, 0.0 };
            fractal(point, 0);

            double distance = sqrt(pow(point.x - camera.x, 2.0) + pow(point.y - camera.y, 2.0));

            if (distance == 0.0) {
                fprintf(file, "%d %d %d ", (int)(background.red * 255.0), (int)(background.green * 255.0), (int)(background.blue * 255.0));
            } else if (distance < 1.0) {
                double t = distance / 1.0;
                fprintf(file, "%d %d %d ", (int)(foreground.red * 255.0 * t), (int)(foreground.green * 255.0 * t), (int)(foreground.blue * 255.0 * t));
            } else {
                fprintf(file, " ");
            }
        }
    }

    fclose(file);
}

int main() {
    srand(time(NULL));

    struct Point camera = { rand() % WIDTH, rand() % HEIGHT, 0.0 };
    struct Color background = { COLOR_BLACK, COLOR_BLACK, COLOR_BLACK };
    struct Color foreground = { COLOR_RED, COLOR_GREEN, COLOR_BLUE };

    render(WIDTH, HEIGHT, camera, background, foreground);

    return 0;
}