//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// a pair of integers
typedef struct {
    int x, y;
} pt;

// a line segment
typedef struct {
    pt p, q;
} seg;

// returns the squared distance between two points
double sqdist(pt a, pt b) {
    return ((double)(b.x - a.x) * (b.x - a.x) + (double)(b.y - a.y) * (b.y - a.y));
}

// returns the closest pair of points in a set of points
pt closest_pair(pt *pts, int n) {
    pt best_pair;
    double best_dist = 1e9;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double dist = sqdist(pts[i], pts[j]);
            if (dist < best_dist) {
                best_dist = dist;
                best_pair = (pt){(pts[i].x + pts[j].x) / 2, (pts[i].y + pts[j].y) / 2};
            }
        }
    }
    return best_pair;
}

// prints a point
void print_pt(pt p) {
    printf("(%d, %d)\n", p.x, p.y);
}

int main() {
    // a set of points
    pt pts[] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};
    int n = sizeof(pts) / sizeof(pts[0]);

    // find the closest pair of points
    pt best_pair = closest_pair(pts, n);

    // print the closest pair of points
    printf("The closest pair of points is:\n");
    print_pt(best_pair);

    return 0;
}