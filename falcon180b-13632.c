//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define NUM_CELLS (WIDTH * HEIGHT)

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
} WeatherCell;

void initWeather(WeatherCell* weather, int seed) {
    srand(seed);
    for (int i = 0; i < NUM_CELLS; i++) {
        weather[i].temperature = rand() % 101;
        weather[i].humidity = rand() % 101;
        weather[i].windSpeed = rand() % 101;
    }
}

void printWeather(const WeatherCell* weather) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d ", weather[(y * WIDTH) + x].temperature);
        }
        printf("\n");
    }
}

void updateWeather(WeatherCell* weather) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = 0;
            int sum = 0;

            if (y > 0 && x > 0) {
                sum += weather[(y - 1) * WIDTH + x - 1].temperature;
                neighbors++;
            }
            if (y > 0 && x < WIDTH - 1) {
                sum += weather[(y - 1) * WIDTH + x + 1].temperature;
                neighbors++;
            }
            if (y < HEIGHT - 1 && x > 0) {
                sum += weather[(y + 1) * WIDTH + x - 1].temperature;
                neighbors++;
            }
            if (y < HEIGHT - 1 && x < WIDTH - 1) {
                sum += weather[(y + 1) * WIDTH + x + 1].temperature;
                neighbors++;
            }

            if (neighbors > 0) {
                weather[y * WIDTH + x].temperature = (sum / neighbors) + rand() % 6 - 3;
            }
        }
    }
}

int main() {
    WeatherCell weather[NUM_CELLS];
    initWeather(weather, time(NULL));

    while (1) {
        system("clear");
        printWeather(weather);
        updateWeather(weather);
        usleep(100000);
    }

    return 0;
}