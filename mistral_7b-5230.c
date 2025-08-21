//MISTRAL-7B DATASET v1.0 Category: Data mining ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    int id;
    float x, y;
} Point;

void normalize(Point points[], int n) {
    float sum_x = 0, sum_y = 0, sum_xx = 0, sum_xy = 0;

    for (int i = 0; i < n; i++) {
        sum_x += points[i].x;
        sum_y += points[i].y;
        sum_xx += pow(points[i].x, 2);
        sum_xy += points[i].x * points[i].y;
    }

    float denominator = sqrt(pow(sum_xx, 2) - pow(sum_xy, 2) + pow(sum_x, 2) * pow(sum_y, 2) / (1.0f * (n - 1)));

    for (int i = 0; i < n; i++) {
        points[i].x = (points[i].x - sum_x / n) / denominator;
        points[i].y = (points[i].y - sum_y / n) / denominator;
    }
}

void print_points(Point points[], int n) {
    printf("ID\tX\tY\n");
    for (int i = 0; i < n; i++)
        printf("%d\t%.2f\t%.2f\n", points[i].id, points[i].x, points[i].y);
}

int main(void) {
    int n = 3;
    Point points[n];

    for (int i = 0; i < n; i++) {
        points[i].id = i + 1;
        points[i].x = rand() % 10 + 1;
        points[i].y = rand() % 10 + 1;
        printf("Point %d: (%d, %d)\n", i + 1, points[i].x, points[i].y);
    }

    normalize(points, n);

    printf("\nNormalized points:\n");
    print_points(points, n);

    return 0;
}