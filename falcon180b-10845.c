//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10 // number of intersections
#define M 20 // number of lanes at each intersection
#define RED 0 // traffic light is red
#define GREEN 1 // traffic light is green

int trafficLight[N][M]; // traffic light status at each intersection and lane
int carCount[N][M]; // number of cars waiting at each intersection and lane

void init() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            trafficLight[i][j] = RED;
            carCount[i][j] = 0;
        }
    }
}

void addCar(int i, int j) {
    carCount[i][j]++;
}

void removeCar(int i, int j) {
    carCount[i][j]--;
}

void changeLight(int i, int j) {
    if (trafficLight[i][j] == RED) {
        trafficLight[i][j] = GREEN;
    } else {
        trafficLight[i][j] = RED;
    }
}

void moveCars() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (trafficLight[i][j] == GREEN && carCount[i][j] > 0) {
                printf("Cars moving at intersection %d, lane %d\n", i+1, j+1);
                removeCar(i, j);
            }
        }
    }
}

void waitCars() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (trafficLight[i][j] == RED && carCount[i][j] > 0) {
                printf("Cars waiting at intersection %d, lane %d\n", i+1, j+1);
            }
        }
    }
}

int main() {
    int i, j, k;
    init();
    srand(time(0));
    for (k = 0; k < 100; k++) {
        for (i = 0; i < N; i++) {
            for (j = 0; j < M; j++) {
                if (trafficLight[i][j] == RED) {
                    changeLight(i, j);
                }
            }
        }
        waitCars();
        moveCars();
        printf("\n");
    }
    return 0;
}