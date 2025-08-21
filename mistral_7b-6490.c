//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define NUM_WEATHERS 7

typedef struct Weather {
    char name[10];
    float temp;
    float humidity;
    int precipitation;
} Weather;

Weather weather_list[NUM_WEATHERS] = {
    {"Whimsyshower", 23.5, 68.3, 1},
    {"Drizzlewoods", 17.2, 85.7, 3},
    {"Cloudburstfield", 12.9, 91.5, 5},
    {"Frostfog", 5.6, 99.1, 7},
    {"Sunbakeplains", 35.1, 22.3, 0},
    {"Thunderstormynebula", 42.2, 33.4, 2},
    {"Snowdreamland", 0.2, 100.0, 4}
};

void print_screen(Weather current_weather) {
    int i, j;
    int sky_color = (int)(current_weather.temp * 10.0);
    int ground_color = (int)(current_weather.humidity * 15.0);

    system("clear");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i < 2 || i > HEIGHT - 2) { // sky
                printf("%c", (char)(32 + (sky_color % 128)));
                sky_color++;
            } else if (j < WIDTH / 2) { // left half
                if (current_weather.precipitation > 0) {
                    printf("%c", (current_weather.precipitation > 4 ? 'R' : '.'));
                    current_weather.precipitation--;
                } else {
                    printf("%c", (rand() % 3) == 0 ? '.' : ' ');
                }
            } else { // right half
                printf("%c", (ground_color > 127 ? '*' : '.'));
                ground_color++;
            }
        }
        printf("\n");
    }

    printf("%s Temperature: %.2f C\n", current_weather.name, current_weather.temp);
    printf("%s Humidity: %.2f %%\n", current_weather.name, current_weather.humidity);
}

void simulate_weather(Weather* current_weather) {
    current_weather->temp += (rand() % 5 + 1) * 0.1;
    current_weather->humidity += (rand() % 5 + 1) * 0.05;

    if (current_weather->humidity > 100.0) {
        current_weather->precipitation++;
    }

    if (current_weather->temp > 30.0) {
        strcpy(current_weather->name, "Sunbakeplains");
    } else if (current_weather->temp < 0.0) {
        strcpy(current_weather->name, "Snowdreamland");
    } else {
        int index = rand() % NUM_WEATHERS;
        strcpy(current_weather->name, weather_list[index].name);
    }
}

int main() {
    srand(time(NULL));

    Weather current_weather = weather_list[0];

    while (1) {
        print_screen(current_weather);
        simulate_weather(&current_weather);
        sleep(1);
    }

    return 0;
}