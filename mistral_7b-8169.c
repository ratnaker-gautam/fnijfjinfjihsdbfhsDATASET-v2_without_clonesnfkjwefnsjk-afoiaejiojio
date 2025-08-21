//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define WIDTH 51
#define HEIGHT 21
#define CELSIUS_TO_FAHRENHEIT(x) ((x)*9.0/5.0+32.0)

typedef struct {
    double temperature;
    char symbol;
} Weather;

Weather weather[WIDTH][HEIGHT];
const char *symbols[16] = {
    "[\\]", "|", "\\", "/", "-", "=", "+", "*", "o", "x", ".", "D", "S", "B", "H"
};

void print_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0 || j == WIDTH - 1)
                printf("%2d |", i);
            else
                printf("%c ", symbols[(int)(weather[j][i].temperature / 10) % 16]);
        }
        printf("\n");
    }
}

void update_weather() {
    srand(time(NULL));
    double random = (double)rand() / RAND_MAX;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            double temperature = CELSIUS_TO_FAHRENHEIT(rand() % 40 - 20);
            weather[j][i].temperature = temperature;
            weather[j][i].symbol = symbols[(int)(temperature / 10) % 16];
            if (i > 0 && j > 0 && i < HEIGHT - 1 && j < WIDTH - 1) {
                if (weather[j - 1][i - 1].temperature > temperature)
                    temperature += random * 2;
                if (weather[j][i - 1].temperature > temperature)
                    temperature += random;
                if (weather[j + 1][i - 1].temperature > temperature)
                    temperature += random;
                if (weather[j - 1][i].temperature > temperature)
                    temperature += random;
                if (weather[j][i + 1].temperature > temperature)
                    temperature += random;
                if (weather[j + 1][i].temperature > temperature)
                    temperature += random;
                if (weather[j - 1][i + 1].temperature > temperature)
                    temperature += random;
                if (weather[j][i + 1].temperature > temperature)
                    temperature += random;
                if (weather[j + 1][i + 1].temperature > temperature)
                    temperature += random;
            }
            weather[j][i].symbol = symbols[(int)(temperature / 10) % 16];
        }
    }
}

int main() {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            weather[j][i].temperature = 0;

    for (int day = 0; day < 10; day++) {
        update_weather();
        printf("\nDay %d\n", day + 1);
        print_map();
        sleep(1);
        system("clear");
    }

    return 0;
}