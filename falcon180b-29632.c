//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000
#define PI 3.14159265358979323846

typedef struct {
    int x;
    int y;
} Point;

void generate_random_points(Point points[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        points[i].x = rand() % MAX_SIZE;
        points[i].y = rand() % MAX_SIZE;
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

int closest_pair(Point points[], int size) {
    int min_distance = MAX_SIZE;
    int closest_pair_index = 0;
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            double distance_ij = distance(points[i], points[j]);
            if (distance_ij < min_distance) {
                min_distance = distance_ij;
                closest_pair_index = i;
            }
        }
    }
    return closest_pair_index;
}

int main() {
    Point points[MAX_SIZE];
    int size = rand() % MAX_SIZE + 1;
    generate_random_points(points, size);

    int closest_pair_index = closest_pair(points, size);
    printf("The closest pair of points is between point %d and point %d\n", closest_pair_index, (closest_pair_index + 1) % size);

    return 0;
}