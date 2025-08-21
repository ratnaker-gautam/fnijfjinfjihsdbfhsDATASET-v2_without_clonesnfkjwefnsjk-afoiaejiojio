//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define DROPS 500

enum {
    CLEAR_SKY = 0,
    FEW_CLOUDS = 1,
    SCATTERED_CLOUDS = 2,
    BROKEN_CLOUDS = 3,
    SHOWER_RAIN = 4,
    THUNDERSTORM = 5
};

void init_weather(int weather[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            weather[y][x] = rand() % 6;
        }
    }
}

void print_weather(int weather[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            switch (weather[y][x]) {
                case CLEAR_SKY:
                    printf(". ");
                    break;
                case FEW_CLOUDS:
                    printf(" - ");
                    break;
                case SCATTERED_CLOUDS:
                    printf(" + ");
                    break;
                case BROKEN_CLOUDS:
                    printf(" * ");
                    break;
                case SHOWER_RAIN:
                    printf("! ");
                    break;
                case THUNDERSTORM:
                    printf(" @ ");
                    break;
            }
        }
        printf("\n");
    }
}

void simulate_weather(int weather[HEIGHT][WIDTH], int duration) {
    int drops_left = DROPS;

    while (drops_left > 0 && duration > 0) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (weather[y][x] == CLEAR_SKY || weather[y][x] == FEW_CLOUDS) {
            weather[y][x] = SHOWER_RAIN;
            --drops_left;
        }

        --duration;
    }
}

int main() {
    int weather[HEIGHT][WIDTH];
    init_weather(weather);

    printf("The weather forecast for today:\n");
    print_weather(weather);

    int duration;
    printf("How long do you want to simulate the weather? ");
    scanf("%d", &duration);

    simulate_weather(weather, duration);

    printf("\nThe weather forecast after %d minutes:\n", duration);
    print_weather(weather);

    return 0;
}