//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point start;
    Point end;
} Line;

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

int main() {
    int n, i, j, k;
    Point points[1000];
    Line lines[1000];
    double min_distance = 0;
    srand(time(NULL));

    printf("Enter the number of points: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        points[i].x = rand() % 1000;
        points[i].y = rand() % 1000;
    }

    for(i = 0; i < n - 1; i++) {
        lines[i].start = points[i];
        lines[i].end = points[i + 1];
    }

    for(i = 0; i < n - 1; i++) {
        min_distance = distance(lines[i].start, lines[i].end);

        for(j = i + 1; j < n - 1; j++) {
            if(distance(lines[j].start, lines[j].end) < min_distance) {
                min_distance = distance(lines[j].start, lines[j].end);
            }
        }

        if(min_distance == distance(lines[i].start, lines[i].end)) {
            lines[i].start.x += 1;
        } else {
            lines[i].start.x -= 1;
        }
    }

    printf("The minimum distance between any two lines is: %lf\n", min_distance);

    return 0;
}