//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 50

char weather[HEIGHT][WIDTH];

void initWeather() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather[i][j] = '.';
        }
    }
}

void printWeather() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", weather[i][j]);
        }
        printf("\n");
    }
}

void simulateWeather() {
    int sunny = 0;
    int cloudy = 0;
    int rainy = 0;
    int thunder = 0;

    srand(time(0));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int randNum = rand() % 4;

            if (randNum == 0) {
                weather[i][j] = 'S';
                sunny++;
            } else if (randNum == 1) {
                weather[i][j] = 'C';
                cloudy++;
            } else if (randNum == 2) {
                weather[i][j] = 'R';
                rainy++;
            } else {
                weather[i][j] = 'T';
                thunder++;
            }
        }
    }

    printf("Weather simulation:\n");
    printf("Sunny: %d\n", sunny);
    printf("Cloudy: %d\n", cloudy);
    printf("Rainy: %d\n", rainy);
    printf("Thunder: %d\n", thunder);

    printWeather();
}

int main() {
    initWeather();
    simulateWeather();

    return 0;
}