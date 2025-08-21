//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MIN_TEMP -10
#define MAX_TEMP 45

struct day {
    int temperature;
    char weather[20];
};

void generate_weather(struct day *day) {
    int random_temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    switch (random_temp) {
        case MIN_TEMP - 5:
        case MIN_TEMP - 4:
        case MIN_TEMP - 3:
        case MIN_TEMP - 2:
        case MIN_TEMP - 1:
            strcpy(day->weather, "Freezing");
            break;
        case MIN_TEMP:
        case MIN_TEMP + 1:
        case MIN_TEMP + 2:
        case MIN_TEMP + 3:
        case MIN_TEMP + 4:
        case MIN_TEMP + 5:
            strcpy(day->weather, "Cold");
            break;
        case MIN_TEMP + 6:
        case MIN_TEMP + 7:
        case MIN_TEMP + 8:
        case MIN_TEMP + 9:
        case MIN_TEMP + 10:
            strcpy(day->weather, "Cool");
            break;
        case MIN_TEMP + 11:
        case MIN_TEMP + 12:
        case MIN_TEMP + 13:
        case MIN_TEMP + 14:
        case MIN_TEMP + 15:
            strcpy(day->weather, "Mild");
            break;
        case MIN_TEMP + 16:
        case MIN_TEMP + 17:
        case MIN_TEMP + 18:
        case MIN_TEMP + 19:
        case MIN_TEMP + 20:
            strcpy(day->weather, "Warm");
            break;
        case MIN_TEMP + 21:
        case MIN_TEMP + 22:
        case MIN_TEMP + 23:
        case MIN_TEMP + 24:
        case MIN_TEMP + 25:
            strcpy(day->weather, "Hot");
            break;
        default:
            strcpy(day->weather, "Scorching");
            break;
    }
    day->temperature = random_temp;
}

int main() {
    srand(time(NULL));
    struct day weather_data[MAX_DAYS];
    for (int i = 0; i < MAX_DAYS; i++) {
        generate_weather(&weather_data[i]);
    }
    printf("Weather forecast for the next %d days:\n", MAX_DAYS);
    for (int i = 0; i < MAX_DAYS; i++) {
        printf("%d: %s, %d degrees Celsius\n", i + 1, weather_data[i].weather, weather_data[i].temperature);
    }
    return 0;
}