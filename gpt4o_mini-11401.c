//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: real-life
#include <stdio.h>

#define MAX_CITIES 10

void displayMatrix(int matrix[MAX_CITIES][MAX_CITIES], int cities) {
    for (int i = 0; i < cities; i++) {
        for (int j = 0; j < cities; j++) {
            printf("%d\t", matrix[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int a[MAX_CITIES][MAX_CITIES], int b[MAX_CITIES][MAX_CITIES], int result[MAX_CITIES][MAX_CITIES], int cities) {
    for (int i = 0; i < cities; i++) {
        for (int j = 0; j < cities; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

void multiplyMatrices(int a[MAX_CITIES][MAX_CITIES], int b[MAX_CITIES][MAX_CITIES], int result[MAX_CITIES][MAX_CITIES], int cities) {
    for (int i = 0; i < cities; i++) {
        for (int j = 0; j < cities; j++) {
            result[i][j] = 0;
            for (int k = 0; k < cities; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

void initializeDistanceMatrix(int matrix[MAX_CITIES][MAX_CITIES], int cities) {
    // Example distances between cities (0 - no distance)
    for (int i = 0; i < cities; i++) {
        for (int j = 0; j < cities; j++) {
            if (i == j) {
                matrix[i][j] = 0; // distance to self is 0
            } else {
                matrix[i][j] = (i + j + 1) * 10; // arbitrary distance
            }
        }
    }
}

int main() {
    int distances1[MAX_CITIES][MAX_CITIES];
    int distances2[MAX_CITIES][MAX_CITIES];
    int result[MAX_CITIES][MAX_CITIES];
    
    int cities = 5;

    // Initialize distance matrices
    initializeDistanceMatrix(distances1, cities);
    initializeDistanceMatrix(distances2, cities);

    printf("Distance Matrix from City 1 to City 5:\n");
    displayMatrix(distances1, cities);

    printf("\nDistance Matrix from City 6 to City 10:\n");
    displayMatrix(distances2, cities);

    // Matrix Addition
    addMatrices(distances1, distances2, result, cities);
    printf("\nResult of Adding Two Distance Matrices:\n");
    displayMatrix(result, cities);

    // Matrix Multiplication
    multiplyMatrices(distances1, distances2, result, cities);
    printf("\nResult of Multiplying Two Distance Matrices:\n");
    displayMatrix(result, cities);

    return 0;
}