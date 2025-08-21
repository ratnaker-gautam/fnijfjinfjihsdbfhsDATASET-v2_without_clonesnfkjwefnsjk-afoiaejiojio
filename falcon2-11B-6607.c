//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int cars[10];
    int i, j, n, m;
    int max_cars, min_cars;

    srand(time(0));

    // Generate random number of cars
    n = rand() % 100 + 10;

    // Generate random speed of cars
    for (i = 0; i < n; i++) {
        cars[i] = rand() % 100 + 1;
    }

    // Sort cars by speed
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (cars[i] > cars[j]) {
                int temp = cars[i];
                cars[i] = cars[j];
                cars[j] = temp;
            }
        }
    }

    // Output sorted cars
    printf("Sorted cars: ");
    for (i = 0; i < n; i++) {
        printf("%d ", cars[i]);
    }
    printf("\n");

    // Calculate maximum and minimum cars
    max_cars = cars[0];
    min_cars = cars[0];
    for (i = 1; i < n; i++) {
        if (cars[i] > max_cars) {
            max_cars = cars[i];
        }
        if (cars[i] < min_cars) {
            min_cars = cars[i];
        }
    }

    // Output maximum and minimum cars
    printf("Maximum cars: %d\n", max_cars);
    printf("Minimum cars: %d\n", min_cars);

    return 0;
}