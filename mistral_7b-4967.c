//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SQUARE_SIZE 10
#define NUM_POINTS 10

typedef struct {
    int x, y;
} Point;

double euclidean_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void print_ascii_art(char art[][NUM_POINTS], Point points[NUM_POINTS]) {
    int i, j;
    for (i = 0; i < NUM_POINTS; i++) {
        for (j = 0; j < NUM_POINTS; j++) {
            double dist = euclidean_distance(points[i], points[j]);
            int intensity = (int)(dist * 5.0);
            if (intensity > 12)
                art[i][j] = '*';
            else
                art[i][j] = ' ';
        }
    }

    for (i = 0; i < NUM_POINTS; i++) {
        for (j = 0; j < NUM_POINTS; j++) {
            putchar(art[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    Point points[NUM_POINTS];

    for (int i = 0; i < NUM_POINTS; i++) {
        points[i].x = rand() % (SQUARE_SIZE + 1);
        points[i].y = rand() % (SQUARE_SIZE + 1);
    }

    char art[NUM_POINTS][NUM_POINTS];
    memset(art, ' ', sizeof(art));

    printf("Points:\n");
    for (int i = 0; i < NUM_POINTS; i++) {
        printf("(%d, %d)", points[i].x, points[i].y);
    }
    putchar('\n');

    printf("Distance Matrix:\n");
    print_ascii_art(art, points);

    return 0;
}