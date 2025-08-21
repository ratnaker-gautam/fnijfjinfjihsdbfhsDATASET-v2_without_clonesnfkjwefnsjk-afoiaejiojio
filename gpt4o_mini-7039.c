//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 7
#define MAX_TEMP 40
#define MIN_TEMP -10
#define MAX_HUMIDITY 100

typedef struct {
    int day;
    int temperature;
    int humidity;
} Weather;

void generate_weather(Weather *w) {
    for (int i = 0; i < MAX_DAYS; i++) {
        w[i].day = i + 1;
        w[i].temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        w[i].humidity = rand() % (MAX_HUMIDITY + 1);
    }
}

void display_weather(const Weather *w) {
    printf("%-10s %-12s %-12s\n", "Day", "Temperature", "Humidity");
    printf("----------------------------------------\n");
    for (int i = 0; i < MAX_DAYS; i++) {
        printf("%-10d %-12d %-12d\n", w[i].day, w[i].temperature, w[i].humidity);
    }
}

float average_temperature(const Weather *w) {
    int total_temp = 0;
    for (int i = 0; i < MAX_DAYS; i++) {
        total_temp += w[i].temperature;
    }
    return (float)total_temp / MAX_DAYS;
}

float average_humidity(const Weather *w) {
    int total_hum = 0;
    for (int i = 0; i < MAX_DAYS; i++) {
        total_hum += w[i].humidity;
    }
    return (float)total_hum / MAX_DAYS;
}

void forecast_warning(const Weather *w) {
    for (int i = 0; i < MAX_DAYS; i++) {
        if (w[i].temperature > 35) {
            printf("Warning: High temperature expected on Day %d: %d°C\n", w[i].day, w[i].temperature);
        }
        if (w[i].humidity > 80) {
            printf("Warning: High humidity expected on Day %d: %d%%\n", w[i].day, w[i].humidity);
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Weather week_weather[MAX_DAYS];

    generate_weather(week_weather);
    display_weather(week_weather);
    
    printf("\nAverage Temperature: %.2f°C\n", average_temperature(week_weather));
    printf("Average Humidity: %.2f%%\n", average_humidity(week_weather));

    forecast_warning(week_weather);

    return 0;
}