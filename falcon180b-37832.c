//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MAX_HOURS 24
#define MAX_MINUTES 60
#define MAX_SECONDS 60

typedef struct {
    int day;
    int hour;
    int minute;
    int second;
} Time;

void initialize_time(Time* time) {
    time->day = 1;
    time->hour = 0;
    time->minute = 0;
    time->second = 0;
}

void print_time(Time time) {
    printf("%d:%d:%d:%d\n", time.day, time.hour, time.minute, time.second);
}

void advance_time(Time* time, int seconds) {
    time->second += seconds;
    if (time->second >= MAX_SECONDS) {
        time->second -= MAX_SECONDS;
        time->minute++;
    }
    if (time->minute >= MAX_MINUTES) {
        time->minute -= MAX_MINUTES;
        time->hour++;
    }
    if (time->hour >= MAX_HOURS) {
        time->hour -= MAX_HOURS;
        time->day++;
    }
}

int main() {
    srand(time(NULL));
    Time weather = {0};
    initialize_time(&weather);
    int temperature = rand() % 40 - 20;
    int humidity = rand() % 101;
    int pressure = rand() % 101;
    int wind_speed = rand() % 101;
    int wind_direction = rand() % 360;
    printf("Weather simulation starting...\n");
    while (1) {
        print_time(weather);
        printf("Temperature: %d degrees Celsius\n", temperature);
        printf("Humidity: %d%%\n", humidity);
        printf("Air pressure: %d hPa\n", pressure);
        printf("Wind speed: %d m/s\n", wind_speed);
        printf("Wind direction: %d degrees\n", wind_direction);
        printf("\n");
        advance_time(&weather, 1);
        temperature = rand() % 40 - 20;
        humidity = rand() % 101;
        pressure = rand() % 101;
        wind_speed = rand() % 101;
        wind_direction = rand() % 360;
        usleep(1000000);
    }
    return 0;
}