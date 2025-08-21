//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SCREEN_WIDTH 40
#define SCREEN_HEIGHT 10
#define TOTAL_PIXELS SCREEN_WIDTH * SCREEN_HEIGHT

typedef struct {
    float temperature;
    float humidity;
} Weather;

Weather weather[SCREEN_WIDTH][SCREEN_HEIGHT];

void generate_weather(void) {
    srand(time(NULL));
    for (int x = 0; x < SCREEN_WIDTH; x++) {
        for (int y = 0; y < SCREEN_HEIGHT; y++) {
            weather[x][y].temperature = rand() % 30 + 10;
            weather[x][y].humidity = rand() % 51 + 49;
        }
    }
}

void print_screen(void) {
    printf("\033[2J"); // Clear the screen
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            float temp = weather[x][y].temperature;
            float hum = weather[x][y].humidity;

            int color_code;
            if (temp > 25) {
                color_code = 31; // Red
            } else if (temp > 20) {
                color_code = 32; // Green
            } else {
                color_code = 34; // Blue
            }

            printf("\033[%d;%d;%dm%3d ", y + 1, x + 1, color_code, temp);

            if (hum > 50) {
                printf("%c", 173); // Bullet point for humid areas
            }
        }
        printf("\n");
    }
}

int main(void) {
    generate_weather();

    while (1) {
        print_screen();
        sleep(1);
    }

    return 0;
}