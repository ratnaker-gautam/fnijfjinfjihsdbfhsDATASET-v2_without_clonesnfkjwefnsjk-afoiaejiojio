//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate random number between min and max
int randInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate random coordinates within a circle of given radius
void randCoord(int radius, int *x, int *y) {
    *x = randInt(-radius, radius);
    *y = randInt(-radius, radius);
}

// Function to calculate distance between two points
double distance(int x1, int y1, int x2, int y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Function to check if a point lies within a circle of given radius
int inCircle(int x, int y, int cx, int cy, int r) {
    return (distance(x, y, cx, cy) <= r);
}

// Function to simulate random points within a circle and count those that lie within a smaller circle
double piEstimate(int n, int r, int k) {
    int count = 0;
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        int x, y;
        randCoord(r, &x, &y);
        if (inCircle(x, y, 0, 0, k)) {
            count++;
        }
    }
    return (double)count / n * 4;
}

int main() {
    int n, r, k;
    printf("Enter the number of random points to generate: ");
    scanf("%d", &n);
    printf("Enter the radius of the larger circle: ");
    scanf("%d", &r);
    printf("Enter the radius of the smaller circle: ");
    scanf("%d", &k);
    printf("Estimated value of pi: %.4lf\n", piEstimate(n, r, k));
    return 0;
}