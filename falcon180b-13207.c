//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} car;

void init(car *cars, int n) {
    int i;
    for (i = 0; i < n; i++) {
        cars[i].x = rand() % 10;
        cars[i].y = rand() % 10;
    }
}

void print(car *cars, int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("(%d, %d) ", cars[i].x, cars[i].y);
    }
    printf("\n");
}

int move(car *cars, int n, int dx, int dy) {
    int i;
    for (i = 0; i < n; i++) {
        if (cars[i].x + dx >= 0 && cars[i].x + dx < 10 &&
            cars[i].y + dy >= 0 && cars[i].y + dy < 10) {
            cars[i].x += dx;
            cars[i].y += dy;
        }
    }
    return 0;
}

int main() {
    int n, i, choice;
    car cars[10];

    srand(time(NULL));
    init(cars, 10);

    while (1) {
        system("clear");
        printf("Traffic Flow Simulation\n");
        print(cars, 10);
        printf("1. Move all cars one step forward\n");
        printf("2. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                move(cars, 10, 1, 0);
                break;
            case 2:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}