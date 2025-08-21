//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define TEMP_MIN -50
#define TEMP_MAX 50

typedef struct {
    char name[20];
    int temperature;
} City;

City cities[MAX_CITIES];

void init_cities() {
    for (int i = 0; i < MAX_CITIES; ++i) {
        cities[i].temperature = rand() % (TEMP_MAX - TEMP_MIN + 1) + TEMP_MIN;
    }
}

void update_cities() {
    for (int i = 0; i < MAX_CITIES; ++i) {
        cities[i].temperature += rand() % 5 - 2;
        if (cities[i].temperature < TEMP_MIN) {
            cities[i].temperature = TEMP_MIN;
        } else if (cities[i].temperature > TEMP_MAX) {
            cities[i].temperature = TEMP_MAX;
        }
    }
}

void print_cities() {
    for (int i = 0; i < MAX_CITIES; ++i) {
        printf("%s: %d°C\n", cities[i].name, cities[i].temperature);
    }
}

int main() {
    srand(time(NULL));
    init_cities();

    while (1) {
        update_cities();
        print_cities();
        sleep(1);
    }

    return 0;
}