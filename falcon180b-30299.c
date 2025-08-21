//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_TEMPERATURES 100

struct City {
    char name[20];
    int x;
    int y;
    int temperature;
};

struct City cities[MAX_CITIES];

void init() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CITIES; i++) {
        cities[i].temperature = rand() % 100;
    }
}

void draw() {
    for (int i = 0; i < MAX_CITIES; i++) {
        printf("%s: %d\n", cities[i].name, cities[i].temperature);
    }
}

void update() {
    for (int i = 0; i < MAX_CITIES; i++) {
        cities[i].temperature += rand() % 10 - 5;
        if (cities[i].temperature < 0) {
            cities[i].temperature = 0;
        } else if (cities[i].temperature > 100) {
            cities[i].temperature = 100;
        }
    }
}

int main() {
    init();

    while (1) {
        draw();
        update();
        sleep(1);
    }

    return 0;
}