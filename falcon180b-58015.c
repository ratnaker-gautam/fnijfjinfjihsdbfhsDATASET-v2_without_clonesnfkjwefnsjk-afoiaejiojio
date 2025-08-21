//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_RAIN 5
#define MAX_THUNDER 1

typedef struct {
    char symbol;
    int probability;
} WeatherSymbol;

WeatherSymbol weather[7] = {
    {'S', 30},
    {'S', 20},
    {'S', 15},
    {'C', 25},
    {'C', 20},
    {'R', 10},
    {'T', 5}
};

void drawWeather(char weatherType) {
    int i;
    for (i = 0; i < HEIGHT; i++) {
        printf(" ");
    }
    printf("\n");
    for (i = 0; i < WIDTH; i++) {
        switch (weatherType) {
            case 'S':
                printf("*");
                break;
            case 'C':
                printf("@");
                break;
            case 'R':
                printf("$");
                break;
            case 'T':
                printf("#");
                break;
            default:
                printf(" ");
        }
    }
}

int main() {
    srand(time(NULL));
    int weatherType = rand() % 7;
    drawWeather(weather[weatherType].symbol);
    return 0;
}