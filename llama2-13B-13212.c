//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    char day[7];
    char weather[7][25];
} weather_t;

weather_t current_weather;

void set_weather(int day, char *weather_string) {
    current_weather.day[day] = weather_string;
}

void print_weather() {
    int i, j;
    for (i = 0; i < 7; i++) {
        printf("Day %d: ", i + 1);
        for (j = 0; j < 25; j++) {
            printf("%c", current_weather.weather[i][j]);
        }
        printf("\n");
    }
}

void update_weather() {
    srand(time(NULL));
    int weather_index = rand() % 7;
    char weather_string[25];
    for (int i = 0; i < 25; i++) {
        weather_string[i] = ' ';
    }
    weather_string[0] = 'S';
    weather_string[1] = 'u';
    weather_string[2] = 'n';
    weather_string[3] = 'd';
    weather_string[4] = 'a';
    weather_string[5] = 'y';
    weather_string[6] = ' ';
    set_weather(weather_index, weather_string);
}

int main() {
    current_weather.day[0] = "Monday";
    current_weather.weather[0][0] = 'S';
    current_weather.weather[0][1] = 'u';
    current_weather.weather[0][2] = 'n';
    current_weather.weather[0][3] = 'd';
    current_weather.weather[0][4] = 'a';
    current_weather.weather[0][5] = 'y';
    current_weather.weather[0][6] = ' ';

    while (1) {
        update_weather();
        print_weather();
        printf("Enter a number (1-7) to change the weather: ");
        int day = getchar() - '0';
        if (day < 1 || day > 7) {
            printf("Invalid input. Please try again.\n");
            continue;
        }
        set_weather(day, NULL);
    }
    return 0;
}