//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants and variables
#define DAYS_IN_WEEK 7
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60
#define SECONDS_IN_MINUTE 60

int currentDay = 0;
int currentHour = 0;
int currentMinute = 0;
int currentSecond = 0;
int currentWeather = 0;

void displayTime() {
    printf("Current time: %02d:%02d:%02d\n", currentHour, currentMinute, currentSecond);
}

void displayWeather() {
    if (currentWeather == 0) {
        printf("Current weather: Sunny\n");
    } else if (currentWeather == 1) {
        printf("Current weather: Cloudy\n");
    } else if (currentWeather == 2) {
        printf("Current weather: Rainy\n");
    } else if (currentWeather == 3) {
        printf("Current weather: Stormy\n");
    }
}

void updateTime() {
    currentSecond++;
    if (currentSecond == SECONDS_IN_MINUTE) {
        currentSecond = 0;
        currentMinute++;
        if (currentMinute == MINUTES_IN_HOUR) {
            currentMinute = 0;
            currentHour++;
            if (currentHour == HOURS_IN_DAY) {
                currentHour = 0;
                currentDay++;
                if (currentDay == DAYS_IN_WEEK) {
                    currentDay = 0;
                }
            }
        }
    }
}

void updateWeather() {
    if (currentWeather == 0) {
        currentWeather = 1;
    } else if (currentWeather == 1) {
        currentWeather = 2;
    } else if (currentWeather == 2) {
        currentWeather = 3;
    } else if (currentWeather == 3) {
        currentWeather = 0;
    }
}

int main() {
    srand(time(NULL));
    currentWeather = rand() % 4;

    while (1) {
        displayTime();
        displayWeather();
        updateTime();
        updateWeather();
        sleep(1);
    }

    return 0;
}