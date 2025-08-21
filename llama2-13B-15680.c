//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WX_MAX 30
#define WX_MIN 0

typedef struct {
    int hour;
    int temperature;
    int humidity;
    int windSpeed;
} weather_t;

weather_t weather[7];

void init_weather() {
    int i;
    for (i = 0; i < 7; i++) {
        weather[i].hour = i * 24 / 7;
        weather[i].temperature = (rand() % 20) + 20;
        weather[i].humidity = (rand() % 80) + 20;
        weather[i].windSpeed = (rand() % 10) + 2;
    }
}

void print_weather() {
    int i;
    for (i = 0; i < 7; i++) {
        printf("Hour: %d, Temperature: %d, Humidity: %d, Wind Speed: %d\n",
               weather[i].hour, weather[i].temperature, weather[i].humidity, weather[i].windSpeed);
    }
}

void simulate_weather(int num_days) {
    int i, j;
    for (i = 0; i < num_days; i++) {
        for (j = 0; j < 7; j++) {
            weather[j].hour += 24;
            if (weather[j].hour > 1440) {
                weather[j].hour = 0;
            }
        }
        print_weather();
    }
}

int main() {
    srand(time(NULL));
    init_weather();
    simulate_weather(3);
    return 0;
}