//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Romeo and Juliet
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

void init_time(Time* time) {
    time->day = 0;
    time->hour = 0;
    time->minute = 0;
    time->second = 0;
}

void print_time(Time time) {
    printf("%d days, %d hours, %d minutes, %d seconds\n", time.day, time.hour, time.minute, time.second);
}

void advance_time(Time* time, int days, int hours, int minutes, int seconds) {
    time->day += days;
    time->hour += hours;
    time->minute += minutes;
    time->second += seconds;
}

int main() {
    srand(time(NULL));

    int weather_on_day_one = rand() % 2;
    printf("On the first day of our tale, the weather was %s.\n", weather_on_day_one? "sunny" : "rainy");

    Time current_time;
    init_time(&current_time);

    while (current_time.day < MAX_DAYS) {
        int weather = rand() % 2;
        if (weather!= weather_on_day_one) {
            printf("But lo! On the %dth day, the weather changed to %s.\n", current_time.day + 1, weather? "sunny" : "rainy");
            weather_on_day_one = weather;
        }

        int event_type = rand() % 3;
        switch (event_type) {
            case 0:
                printf("No significant events occurred on this day.\n");
                break;
            case 1:
                printf("On this day, Romeo and Juliet had a secret meeting in the gardens.\n");
                break;
            case 2:
                printf("On this day, the Capulet and Montague families engaged in a fierce battle.\n");
                break;
            default:
                printf("An unknown event occurred on this day.\n");
                break;
        }

        advance_time(&current_time, 1, 0, 0, 0);
    }

    return 0;
}