//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_DAYS 365
#define NUM_HOURS 24
#define NUM_MINUTES 60
#define NUM_SECONDS 60
#define NUM_MILLISECONDS 1000

struct weather {
    int temperature;
    int humidity;
    int wind_speed;
};

void set_weather(struct weather *weather, int temperature, int humidity, int wind_speed) {
    weather->temperature = temperature;
    weather->humidity = humidity;
    weather->wind_speed = wind_speed;
}

void print_weather(struct weather *weather) {
    printf("Temperature: %d\n", weather->temperature);
    printf("Humidity: %d\n", weather->humidity);
    printf("Wind Speed: %d\n", weather->wind_speed);
}

int main() {
    srand(time(NULL));

    struct weather weather;

    for (int day = 1; day <= NUM_DAYS; day++) {
        for (int hour = 0; hour < NUM_HOURS; hour++) {
            for (int minute = 0; minute < NUM_MINUTES; minute++) {
                for (int second = 0; second < NUM_SECONDS; second++) {
                    for (int millisecond = 0; millisecond < NUM_MILLISECONDS; millisecond++) {
                        int temperature = rand() % 101;
                        int humidity = rand() % 101;
                        int wind_speed = rand() % 101;

                        set_weather(&weather, temperature, humidity, wind_speed);
                        print_weather(&weather);
                    }
                }
            }
        }
    }

    return 0;
}