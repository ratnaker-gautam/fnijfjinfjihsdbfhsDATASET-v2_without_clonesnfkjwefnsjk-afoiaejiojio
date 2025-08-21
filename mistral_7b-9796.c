//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#define SIZE 100

typedef struct {
    float temp;
    int humidity;
    char weather[20];
} Weather;

void generate_weather(Weather* w) {
    w->temp = rand() / (float)RAND_MAX * 30 + 10;
    w->humidity = rand() % 101;
    strcpy(w->weather, "Sunny");

    switch (rand() % 6) {
        case 0:
            strcpy(w->weather, "Rainy");
            break;
        case 1:
            strcpy(w->weather, "Cloudy");
            break;
        case 2:
            strcpy(w->weather, "Snowy");
            break;
        case 3:
            strcpy(w->weather, "Foggy");
            break;
        case 4:
            strcpy(w->weather, "Partly Cloudy");
            break;
        case 5:
            strcpy(w->weather, "Clear");
            break;
    }
}

void print_weather(const Weather* w) {
    printf("\n==========================\n");
    printf("Weather Report:\n");
    printf("Temperature: %.2f degrees Celsius\n", w->temp);
    printf("Humidity: %d%%\n", w->humidity);
    printf("Weather: %s\n", w->weather);
    printf("==========================\n");
}

int main() {
    srand(time(NULL));

    Weather weather[SIZE];

    for (int i = 0; i < SIZE; ++i) {
        generate_weather(&weather[i]);
    }

    for (int i = 0; i < SIZE; ++i) {
        print_weather(&weather[i]);

        if (i % 5 == 0) {
            printf("\nPress ENTER to get next 5 weather reports\n");
            getchar();
            system("clear"); // for Linux
            // system("cls");    // for Windows
        }
    }

    return 0;
}