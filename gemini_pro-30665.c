//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define MAX_ITER 1000
#define WIDTH 800
#define HEIGHT 600
#define ZOOM 1.0
#define OFFSET_X 0.0
#define OFFSET_Y 0.0

typedef struct {
    int x;
    int y;
} point_t;

typedef struct {
    point_t *points;
    int num_points;
    int capacity;
} point_list_t;

void point_list_init(point_list_t *list) {
    list->points = malloc(sizeof(point_t) * 100);
    list->num_points = 0;
    list->capacity = 100;
}

void point_list_add(point_list_t *list, point_t point) {
    if (list->num_points == list->capacity) {
        list->points = realloc(list->points, sizeof(point_t) * list->capacity * 2);
        list->capacity *= 2;
    }
    list->points[list->num_points++] = point;
}

void point_list_free(point_list_t *list) {
    free(list->points);
}

int mandelbrot(double complex c) {
    double complex z = c;
    int i;
    for (i = 0; i < MAX_ITER; i++) {
        z = z * z + c;
        if (cabs(z) > 2.0) {
            return i;
        }
    }
    return MAX_ITER;
}

void *generate_fractal(void *arg) {
    point_list_t *list = (point_list_t *)arg;
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            double complex c = (x - WIDTH / 2) * ZOOM / WIDTH + OFFSET_X + I * (y - HEIGHT / 2) * ZOOM / HEIGHT + OFFSET_Y;
            int i = mandelbrot(c);
            if (i < MAX_ITER) {
                point_t point = {x, y};
                point_list_add(list, point);
            }
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    point_list_t list;
    point_list_init(&list);

    pthread_t threads[8];
    for (int i = 0; i < 8; i++) {
        pthread_create(&threads[i], NULL, generate_fractal, &list);
    }
    for (int i = 0; i < 8; i++) {
        pthread_join(threads[i], NULL);
    }

    FILE *f = fopen("fractal.ppm", "wb");
    fprintf(f, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int i = 0; i < list.num_points; i++) {
        point_t point = list.points[i];
        fprintf(f, "%d %d %d\n", point.x, point.y, rand() % 256);
    }
    fclose(f);

    point_list_free(&list);
    return 0;
}