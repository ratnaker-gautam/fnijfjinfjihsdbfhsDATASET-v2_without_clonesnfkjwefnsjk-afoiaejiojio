//Gemma-7B DATASET v1.0 Category: Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define TRACK_LENGTH 100

typedef struct Car {
    char name[20];
    int position;
    int speed;
    int lane;
} Car;

void race(Car *cars) {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position = 0;
        cars[i].speed = rand() % 10 + 1;
        cars[i].lane = rand() % 3;
    }

    for (int t = 0; t < TRACK_LENGTH; t++) {
        for (int i = 0; i < MAX_CARS; i++) {
            cars[i].position++;
            if (cars[i].position >= TRACK_LENGTH) {
                cars[i].position = TRACK_LENGTH - 1;
            }

            switch (cars[i].lane) {
                case 0:
                    cars[i].position = (cars[i].position + 1) % TRACK_LENGTH;
                    break;
                case 1:
                    cars[i].position = (cars[i].position + 2) % TRACK_LENGTH;
                    break;
                case 2:
                    cars[i].position = (cars[i].position + 3) % TRACK_LENGTH;
                    break;
            }
        }

        printf("Lap: %d\n", t);
        for (int i = 0; i < MAX_CARS; i++) {
            printf("%s: position %d, speed %d, lane %d\n", cars[i].name, cars[i].position, cars[i].speed, cars[i].lane);
        }
    }

    printf("Winner: %s\n", cars[0].name);
}

int main() {
    Car cars[MAX_CARS];
    race(cars);

    return 0;
}