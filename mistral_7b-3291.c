//MISTRAL-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define MAX_POINTS 1000
#define EPSILON 0.5
#define MIN_POINTS 5

typedef struct {
    double x, y;
    int visited;
} Point;

int is_neighbor(const Point p1, const Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2)) <= EPSILON;
}

void print_point(const Point p) {
    printf("(%lf, %lf)", p.x, p.y);
}

void process_point(Point* points, int size, int index) {
    Point curr = points[index];
    curr.visited = 1;

    printf("Processing point %d (%lf, %lf)\n", index, curr.x, curr.y);
    print_point(curr);
    printf(": ");

    int cluster_id = -1;
    for (int i = 0; i < size; i++) {
        if (i == index) continue;

        if (!points[i].visited && is_neighbor(curr, points[i])) {
            if (cluster_id == -1) {
                cluster_id = index;
            }
            points[i].visited = 1;
            process_point(points, size, i);
        }
    }

    if (cluster_id != -1) {
        printf("belongs to cluster %d\n", cluster_id);
    } else {
        printf("is an outlier\n");
    }
}

int main() {
    Point points[MAX_POINTS];

    int size = 0;

    // Input your points here
    points[size++] = (Point){3.0, 3.0};
    points[size++] = (Point){2.0, 2.0};
    points[size++] = (Point){3.5, 3.5};
    points[size++] = (Point){1.5, 1.5};
    points[size++] = (Point){3.2, 2.8};
    points[size++] = (Point){2.8, 3.2};
    points[size++] = (Point){2.2, 2.2};

    printf("Running DBSCAN clustering algorithm with EPSILON = %lf and MIN_POINTS = %d\n", EPSILON, MIN_POINTS);

    for (int i = 0; i < size; i++) {
        if (!points[i].visited) {
            process_point(points, size, i);
        }
    }

    return 0;
}