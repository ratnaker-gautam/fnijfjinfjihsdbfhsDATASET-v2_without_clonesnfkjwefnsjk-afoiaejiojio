//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60
#define SECONDS_IN_MINUTE 60

// Function prototypes
void generate_weather(int day, int hour, int minute);

int main() {
    srand(time(NULL));
    int day = 0;
    int hour = 0;
    int minute = 0;

    while (1) {
        system("clear");
        printf("Day %d\n", day);
        printf("Hour: %02d\n", hour);
        printf("Minute: %02d\n", minute);
        printf("\n");

        generate_weather(day, hour, minute);

        minute += 5;
        if (minute >= MINUTES_IN_HOUR) {
            minute = 0;
            hour++;
            if (hour >= HOURS_IN_DAY) {
                hour = 0;
                day++;
                if (day >= DAYS_IN_WEEK) {
                    day = 0;
                }
            }
        }
        sleep(5);
    }

    return 0;
}

void generate_weather(int day, int hour, int minute) {
    int weather_type = rand() % 5;

    switch (weather_type) {
        case 0:
            printf("Sunny\n");
            break;
        case 1:
            printf("Rainy\n");
            break;
        case 2:
            printf("Cloudy\n");
            break;
        case 3:
            printf("Thunderstorm\n");
            break;
        case 4:
            printf("Snowy\n");
            break;
        default:
            printf("Unknown weather\n");
            break;
    }
}