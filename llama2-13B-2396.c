//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WEATHER_LEN 100

typedef struct {
    char day[WEATHER_LEN];
    char high[WEATHER_LEN];
    char low[WEATHER_LEN];
    char condition[WEATHER_LEN];
} weather_t;

weather_t current_weather = {
    "Sunny", "80", "60", "Clear"
};

void update_weather() {
    srand(time(NULL));
    int temperature_range = 20;
    int temperature_high = current_weather.high[0] + (rand() % temperature_range) - (temperature_range / 2);
    int temperature_low = current_weather.low[0] + (rand() % temperature_range) - (temperature_range / 2);
    char condition = "Partly Cloudy";

    if (temperature_high > temperature_low) {
        condition = "Sunny";
    } else if (temperature_high < temperature_low) {
        condition = "Rainy";
    }

    current_weather.day[0] = "Today";
    current_weather.high[0] = temperature_high;
    current_weather.low[0] = temperature_low;
    current_weather.condition[0] = condition;
}

void print_weather() {
    printf("Today's Weather:\n");
    printf("  Day: %s\n", current_weather.day[0]);
    printf("  High: %s\n", current_weather.high[0]);
    printf("  Low: %s\n", current_weather.low[0]);
    printf("  Condition: %s\n", current_weather.condition[0]);
}

int main() {
    update_weather();
    print_weather();

    return 0;
}