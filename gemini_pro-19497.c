//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int x1, y1, x2, y2;
} LineSegment;

typedef struct {
    LineSegment line;
    int result;
} IntersectionResult;

void *check_intersection(void *arg) {
    IntersectionResult *result = (IntersectionResult *)arg;
    LineSegment line1 = result->line;
    int x1 = line1.x1, y1 = line1.y1, x2 = line1.x2, y2 = line1.y2;

    for (int i = 0; i < 100000; i++) {
        int rand_x1 = rand() % 1000;
        int rand_y1 = rand() % 1000;
        int rand_x2 = rand() % 1000;
        int rand_y2 = rand() % 1000;

        LineSegment line2 = {rand_x1, rand_y1, rand_x2, rand_y2};
        int x3 = line2.x1, y3 = line2.y1, x4 = line2.x2, y4 = line2.y2;

        int dx1 = x2 - x1;
        int dy1 = y2 - y1;
        int dx2 = x4 - x3;
        int dy2 = y4 - y3;

        float denom = dy2 * dx1 - dx2 * dy1;
        if (denom == 0)
            continue;

        float s = (dy2 * (x1 - x3) - dx2 * (y1 - y3)) / denom;
        float t = (dx1 * (y1 - y3) - dy1 * (x1 - x3)) / denom;

        if (s >= 0 && s <= 1 && t >= 0 && t <= 1) {
            result->result = 1;
            return NULL;
        }
    }

    result->result = 0;
    return NULL;
}

int main() {
    int num_threads = 4;
    pthread_t threads[num_threads];

    LineSegment line = {0, 0, 100, 100};

    IntersectionResult results[num_threads];
    for (int i = 0; i < num_threads; i++) {
        results[i].line = line;
        results[i].result = 0;
        pthread_create(&threads[i], NULL, check_intersection, &results[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    int has_intersection = 0;
    for (int i = 0; i < num_threads; i++) {
        has_intersection |= results[i].result;
    }

    printf("Line has intersection: %s\n", has_intersection ? "Yes" : "No");

    return 0;
}