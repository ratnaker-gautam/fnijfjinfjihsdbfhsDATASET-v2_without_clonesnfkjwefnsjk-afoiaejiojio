//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define RAIN 0
#define SUN 1

typedef struct {
    int weather;
    int temp;
} Weather;

Weather sky[SIZE];

void genWeather() {
    int i, r;
    for (i = 0; i < SIZE; i++) {
        r = rand() % 2;
        sky[i].weather = r;
        sky[i].temp = 32 + rand() % 10;
    }
}

void printWeather() {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (sky[i].weather == RAIN)
            printf("Rain: %d\n", sky[i].temp);
        else
            printf("Sun: %d\n", sky[i].temp);
    }
}

int main() {
    srand(time(NULL));
    genWeather();
    printWeather();

    while (1) {
        int i, j, w, t;
        for (i = 0; i < SIZE; i++) {
            w = sky[i].weather;
            t = sky[i].temp;
            for (j = 0; j < SIZE; j++) {
                if (i != j && sky[j].weather == w) {
                    sky[i].weather = (w + 1) % 2;
                    sky[i].temp += rand() % 3 - 1;
                    sky[j].weather = (w + 1) % 2;
                    sky[j].temp += rand() % 3 - 1;
                }
            }
        }
        printWeather();
        sleep(1);
    }

    return 0;
}