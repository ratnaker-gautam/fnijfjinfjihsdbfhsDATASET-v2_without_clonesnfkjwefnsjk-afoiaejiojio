//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

// Define a function to calculate the Manhattan distance between two points
int manhattanDistance(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

// Define a function to calculate the Euclidean distance between two points
double euclideanDistance(int x1, int y1, int x2, int y2) {
    return sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2));
}

// Define a function to calculate the Manhattan distance between two points using a recursive approach
int manhattanDistanceRecursive(int x1, int y1, int x2, int y2) {
    if (x1 == x2 && y1 == y2) {
        return 0;
    } else if (x1 > x2 || y1 > y2) {
        return manhattanDistance(x1, y1, x2, y2) + manhattanDistanceRecursive(x1, y1, x2, y2);
    } else {
        return manhattanDistance(x1, y1, x2, y2);
    }
}

// Define a function to calculate the Euclidean distance between two points using a recursive approach
double euclideanDistanceRecursive(int x1, int y1, int x2, int y2) {
    if (x1 == x2 && y1 == y2) {
        return 0;
    } else if (x1 > x2 || y1 > y2) {
        return euclideanDistance(x1, y1, x2, y2) + euclideanDistanceRecursive(x1, y1, x2, y2);
    } else {
        return euclideanDistance(x1, y1, x2, y2);
    }
}

int main() {
    // Define two points
    int x1 = 0;
    int y1 = 0;
    int x2 = 10;
    int y2 = 10;

    // Calculate the Manhattan distance between the two points
    int manhattanDistanceResult = manhattanDistance(x1, y1, x2, y2);
    printf("Manhattan distance: %d\n", manhattanDistanceResult);

    // Calculate the Euclidean distance between the two points
    double euclideanDistanceResult = euclideanDistance(x1, y1, x2, y2);
    printf("Euclidean distance: %f\n", euclideanDistanceResult);

    // Calculate the Manhattan distance between the two points using a recursive approach
    int manhattanDistanceRecursiveResult = manhattanDistanceRecursive(x1, y1, x2, y2);
    printf("Manhattan distance using recursion: %d\n", manhattanDistanceRecursiveResult);

    // Calculate the Euclidean distance between the two points using a recursive approach
    double euclideanDistanceRecursiveResult = euclideanDistanceRecursive(x1, y1, x2, y2);
    printf("Euclidean distance using recursion: %f\n", euclideanDistanceRecursiveResult);

    return 0;
}