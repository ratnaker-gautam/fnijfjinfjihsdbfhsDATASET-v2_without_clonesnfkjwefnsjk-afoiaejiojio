//GEMINI-pro DATASET v1.0 Category: QR code reader ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>
#include <complex.h>
#include <limits.h>
#include <float.h>

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    point *points;
    int n;
} polygon;

polygon *new_polygon(int n) {
    polygon *poly = malloc(sizeof(polygon));
    poly->points = malloc(sizeof(point) * n);
    poly->n = n;
    return poly;
}

void free_polygon(polygon *poly) {
    free(poly->points);
    free(poly);
}

int main(int argc, char **argv) {
    int n;
    scanf("%d", &n);
    polygon *poly = new_polygon(n);
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &poly->points[i].x, &poly->points[i].y);
    }

    int min_x = INT_MAX;
    int min_y = INT_MAX;
    int max_x = INT_MIN;
    int max_y = INT_MIN;
    for (int i = 0; i < n; i++) {
        if (poly->points[i].x < min_x) {
            min_x = poly->points[i].x;
        }
        if (poly->points[i].y < min_y) {
            min_y = poly->points[i].y;
        }
        if (poly->points[i].x > max_x) {
            max_x = poly->points[i].x;
        }
        if (poly->points[i].y > max_y) {
            max_y = poly->points[i].y;
        }
    }

    int width = max_x - min_x + 1;
    int height = max_y - min_y + 1;
    int **image = malloc(sizeof(int *) * height);
    for (int i = 0; i < height; i++) {
        image[i] = malloc(sizeof(int) * width);
        for (int j = 0; j < width; j++) {
            image[i][j] = 0;
        }
    }

    for (int i = 0; i < n; i++) {
        int x = poly->points[i].x - min_x;
        int y = poly->points[i].y - min_y;
        image[y][x] = 1;
    }

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%d", image[i][j]);
        }
        printf("\n");
    }

    free_polygon(poly);
    for (int i = 0; i < height; i++) {
        free(image[i]);
    }
    free(image);
    return 0;
}