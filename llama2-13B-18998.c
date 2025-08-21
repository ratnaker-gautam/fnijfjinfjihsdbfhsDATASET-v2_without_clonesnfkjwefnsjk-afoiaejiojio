//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WX_MAX 100
#define WX_MIN -50

typedef struct {
    int temperature;
    int humidity;
    int wind_speed;
} weather_t;

weather_t weather[WX_MAX];
int current_weather = 0;

void init_weather() {
    int i;
    for (i = 0; i < WX_MAX; i++) {
        weather[i].temperature = (rand() % 100) + WX_MIN;
        weather[i].humidity = (rand() % 100) + 10;
        weather[i].wind_speed = (rand() % 100) + 1;
    }
}

void update_weather() {
    int i;
    for (i = 0; i < WX_MAX; i++) {
        if (weather[i].temperature > 30) {
            weather[i].temperature -= 2;
        } else if (weather[i].temperature < 10) {
            weather[i].temperature += 2;
        }
        if (weather[i].humidity > 80) {
            weather[i].humidity -= 10;
        } else if (weather[i].humidity < 20) {
            weather[i].humidity += 10;
        }
        if (weather[i].wind_speed > 5) {
            weather[i].wind_speed -= 1;
        } else if (weather[i].wind_speed < 1) {
            weather[i].wind_speed += 1;
        }
    }
}

void print_weather() {
    int i;
    for (i = 0; i < WX_MAX; i++) {
        printf("Weather %d: Temperature: %d, Humidity: %d, Wind Speed: %d\n", i, weather[i].temperature, weather[i].humidity, weather[i].wind_speed);
    }
}

int main() {
    srand(time(NULL));
    init_weather();

    while (1) {
        update_weather();
        print_weather();
    }

    return 0;
}