//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 30
#define WEATHER_TYPES 5

const char *weather_conditions[WEATHER_TYPES] = {
    "Sunny",
    "Rainy",
    "Cloudy",
    "Stormy",
    "Snowy"
};

typedef struct {
    int day;
    const char *condition;
    float temperature;
    float humidity;
} WeatherDay;

void generate_weather_report(WeatherDay *report) {
    srand(time(NULL));
    for (int i = 0; i < NUM_DAYS; i++) {
        report[i].day = i + 1;

        // Randomly select the weather condition
        report[i].condition = weather_conditions[rand() % WEATHER_TYPES];

        // Generate random temperature based on condition
        if (report[i].condition == "Sunny") {
            report[i].temperature = (rand() % 21) + 20; // 20°C to 40°C
        } else if (report[i].condition == "Rainy") {
            report[i].temperature = (rand() % 11) + 15; // 15°C to 25°C
        } else if (report[i].condition == "Cloudy") {
            report[i].temperature = (rand() % 11) + 10; // 10°C to 20°C
        } else if (report[i].condition == "Stormy") {
            report[i].temperature = (rand() % 6) + 10; // 10°C to 15°C
        } else if (report[i].condition == "Snowy") {
            report[i].temperature = (rand() % 11) - 5; // -5°C to 5°C
        }

        // Generate random humidity
        report[i].humidity = (rand() % 101); // 0% to 100%
    }
}

void print_weather_report(const WeatherDay *report) {
    printf("Weather Report for the Month:\n");
    printf("Day\tCondition\tTemperature (°C)\tHumidity (%%)\n");
    printf("------------------------------------------------------\n");
    for (int i = 0; i < NUM_DAYS; i++) {
        printf("%d\t%s\t\t%.2f\t\t\t%.2f\n", 
               report[i].day, 
               report[i].condition, 
               report[i].temperature, 
               report[i].humidity);
    }
}

void simulate_weather() {
    WeatherDay monthly_report[NUM_DAYS];

    generate_weather_report(monthly_report);
    print_weather_report(monthly_report);
}

int main() {
    simulate_weather();
    return 0;
}