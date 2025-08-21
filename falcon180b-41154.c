//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 80
#define DROPS 50
#define TEMP_MIN 0
#define TEMP_MAX 40
#define WIND_MIN 0
#define WIND_MAX 20

char weather_map[HEIGHT][WIDTH];
int temperature;
int wind;
int rain;

void generate_weather_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather_map[i][j] = rand() % 2? '.' : '*';
        }
    }
}

void print_weather_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", weather_map[i][j]);
        }
        printf("\n");
    }
}

void simulate_weather() {
    srand(time(NULL));
    generate_weather_map();

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        weather_map[y][x] = '*';
    }

    temperature = rand() % (TEMP_MAX - TEMP_MIN + 1) + TEMP_MIN;
    wind = rand() % (WIND_MAX - WIND_MIN + 1) + WIND_MIN;
    rain = rand() % 2? 1 : 0;

    printf("Current weather:\n");
    printf("Temperature: %d degrees\n", temperature);
    printf("Wind: %d km/h\n", wind);
    if (rain) {
        printf("Rainy\n");
    } else {
        printf("Sunny\n");
    }
    print_weather_map();
}

int main() {
    simulate_weather();
    return 0;
}