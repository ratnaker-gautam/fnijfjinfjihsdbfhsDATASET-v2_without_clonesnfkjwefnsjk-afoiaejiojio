//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 60
#define HEIGHT 20
#define RAIN_THRESHOLD 50

typedef struct {
    int temp;
    int humidity;
    int rain;
} Cell;

void print_weather(Cell weather[WIDTH][HEIGHT]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%3d%3d%s", weather[j][i].temp, weather[j][i].humidity,
                weather[j][i].rain ? " ☀️" : " ☁️");
        }
        printf("\n");
    }
}

void simulate_weather(Cell weather[WIDTH][HEIGHT]) {
    int i, j, temp_sum, humidity_sum, rain_sum;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            temp_sum = weather[j][i].temp;
            humidity_sum = weather[j][i].humidity;

            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (dx == 0 && dy == 0) continue;

                    int x = j + dx, y = i + dy;
                    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) continue;

                    temp_sum += weather[x][y].temp / 9;
                    humidity_sum += weather[x][y].humidity / 13;
                    rain_sum += weather[x][y].rain;
                }
            }

            weather[j][i].temp = (temp_sum / 16) + rand() % 10 - 5;
            weather[j][i].humidity = (humidity_sum / 16) + rand() % 10;
            weather[j][i].rain = rain_sum > RAIN_THRESHOLD;
        }
    }
}

int main() {
    srand(time(NULL));

    Cell weather[WIDTH][HEIGHT];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather[j][i].temp = rand() % 50 + 5;
            weather[j][i].humidity = rand() % 100;
            weather[j][i].rain = 0;
        }
    }

    for (int i = 0; i < 10; i++) {
        print_weather(weather);
        simulate_weather(weather);
        sleep(1);
        system("clear");
    }

    return 0;
}