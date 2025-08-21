//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: peaceful
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define MAX_LANE 3

typedef struct Car {
    int lane;
    int position;
    int direction;
    int speed;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].lane = rand() % MAX_LANE;
        cars[i].position = rand() % 1000;
        cars[i].direction = rand() % 2;
        cars[i].speed = rand() % 5 + 1;
    }
}

void simulateTrafficFlow() {
    time_t start = time(NULL);
    while (time(NULL) - start < 10) {
        for (int i = 0; i < MAX_CARS; i++) {
            switch (cars[i].direction) {
                case 0:
                    cars[i].position += cars[i].speed;
                    if (cars[i].position >= 1000) {
                        cars[i].position = 0;
                        cars[i].lane = rand() % MAX_LANE;
                    }
                    break;
                case 1:
                    cars[i].position -= cars[i].speed;
                    if (cars[i].position <= 0) {
                        cars[i].position = 1000;
                        cars[i].lane = rand() % MAX_LANE;
                    }
                    break;
            }
        }

        // Collision detection
        for (int i = 0; i < MAX_CARS; i++) {
            for (int j = i + 1; j < MAX_CARS; j++) {
                if (cars[i].lane == cars[j].lane && cars[i].position == cars[j].position) {
                    // Collision!
                    printf("Error: Collision between car %d and car %d.\n", i, j);
                    exit(1);
                }
            }
        }

        // Sleep for a while
        sleep(1);
    }
}

int main() {
    initializeCars();
    simulateTrafficFlow();

    return 0;
}