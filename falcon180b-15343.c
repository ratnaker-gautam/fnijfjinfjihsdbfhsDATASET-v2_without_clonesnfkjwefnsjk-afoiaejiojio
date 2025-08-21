//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MAX_HOURS 24
#define MAX_MINUTES 60
#define MAX_SECONDS 60

struct Weather {
    int temperature;
    int humidity;
    int windSpeed;
};

int main() {
    srand(time(NULL));

    struct Weather weather[MAX_DAYS];

    for (int i = 0; i < MAX_DAYS; i++) {
        weather[i].temperature = rand() % 50 + 1;
        weather[i].humidity = rand() % 101;
        weather[i].windSpeed = rand() % 101;
    }

    int day = 1;
    int hour = 0;
    int minute = 0;
    int second = 0;

    while (day <= MAX_DAYS) {
        for (int i = 0; i < MAX_HOURS; i++) {
            for (int j = 0; j < MAX_MINUTES; j++) {
                for (int k = 0; k < MAX_SECONDS; k++) {
                    printf("Day %d, Hour %d, Minute %d, Second %d, Temperature %d, Humidity %d, Wind Speed %d\n", day, i, j, k, weather[day - 1].temperature, weather[day - 1].humidity, weather[day - 1].windSpeed);
                    fflush(stdout);
                    second++;
                    if (second == MAX_SECONDS) {
                        second = 0;
                        minute++;
                        if (minute == MAX_MINUTES) {
                            minute = 0;
                            hour++;
                            if (hour == MAX_HOURS) {
                                hour = 0;
                                day++;
                                if (day > MAX_DAYS) {
                                    day = MAX_DAYS;
                                }
                            }
                        }
                    }
                    usleep(100000); // sleep for 100ms
                }
            }
        }
    }

    return 0;
}