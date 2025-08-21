//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: surrealist
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

typedef struct {
    int x, y;
    int dx, dy;
} car;

int main() {
    srand(time(NULL));

    int n = 100;
    car cars[n];
    for (int i = 0; i < n; i++) {
        cars[i].x = rand() % 1000;
        cars[i].y = rand() % 1000;
        cars[i].dx = (rand() % 3) - 1;
        cars[i].dy = (rand() % 3) - 1;
    }

    while (1) {
        for (int i = 0; i < n; i++) {
            cars[i].x += cars[i].dx;
            cars[i].y += cars[i].dy;

            if (cars[i].x < 0 || cars[i].x > 1000) {
                cars[i].dx = -cars[i].dx;
            }
            if (cars[i].y < 0 || cars[i].y > 1000) {
                cars[i].dy = -cars[i].dy;
            }
        }

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (cars[i].x == cars[j].x && cars[i].y == cars[j].y) {
                    cars[i].dx = -cars[i].dx;
                    cars[i].dy = -cars[i].dy;
                    cars[j].dx = -cars[j].dx;
                    cars[j].dy = -cars[j].dy;
                }
            }
        }

        for (int i = 0; i < n; i++) {
            printf(".");
        }
        printf("\n");
    }

    return 0;
}