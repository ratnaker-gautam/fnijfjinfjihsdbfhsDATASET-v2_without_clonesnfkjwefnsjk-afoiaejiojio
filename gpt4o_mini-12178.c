//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 10
#define MAX_TEMP 40
#define MIN_TEMP -10

typedef struct {
    int day;
    char* condition;
    int high_temp;
    int low_temp;
} Weather;

const char* weather_conditions[] = {
    "Sunny", "Cloudy", "Rainy", "Stormy", "Snowy", "Windy"
};

void generate_weather(Weather* weather, int days) {
    for (int i = 0; i < days; i++) {
        weather[i].day = i + 1;
        weather[i].condition = weather_conditions[rand() % (sizeof(weather_conditions) / sizeof(char*))];
        weather[i].high_temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        weather[i].low_temp = rand() % (weather[i].high_temp - MIN_TEMP + 1) + MIN_TEMP;
    }
}

void display_weather(const Weather* weather, int days) {
    printf("Weather Forecast for the Next %d Days:\n", days);
    printf("Day\tCondition\tHigh Temp (°C)\tLow Temp (°C)\n");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < days; i++) {
        printf("%d\t%s\t\t%d\t\t%d\n", 
               weather[i].day, 
               weather[i].condition, 
               weather[i].high_temp, 
               weather[i].low_temp);
    }
}

float calculate_average_temperature(const Weather* weather, int days) {
    int total_high = 0;
    int total_low = 0;

    for (int i = 0; i < days; i++) {
        total_high += weather[i].high_temp;
        total_low += weather[i].low_temp;
    }

    return (total_high + total_low) / (2.0 * days);
}

int main() {
    srand(time(0));

    Weather weather[MAX_DAYS];
    generate_weather(weather, MAX_DAYS);

    display_weather(weather, MAX_DAYS);

    float average_temp = calculate_average_temperature(weather, MAX_DAYS);
    printf("\nAverage Temperature over %d days: %.2f °C\n", MAX_DAYS, average_temp);

    return 0;
}