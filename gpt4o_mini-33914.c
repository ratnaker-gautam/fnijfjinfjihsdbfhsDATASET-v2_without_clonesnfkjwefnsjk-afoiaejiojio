//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONDITIONS 4
#define MAX_DAYS 10

typedef struct {
    int day;
    int temperature; // °C
    int humidity;    // %
    char condition[20];
} Weather;

const char* weather_conditions[MAX_CONDITIONS] = {"Sunny", "Cloudy", "Rainy", "Stormy"};

void generate_weather(Weather* forecast, int days) {
    for (int i = 0; i < days; i++) {
        forecast[i].day = i + 1;
        forecast[i].temperature = (rand() % 35) - 5; // Random temperature between -5 and 30 °C
        forecast[i].humidity = rand() % 101; // Random humidity between 0% and 100%
        strcpy(forecast[i].condition, weather_conditions[rand() % MAX_CONDITIONS]);
    }
}

void print_weather(const Weather* forecast, int days) {
    printf("\nWeather Forecast:\n\n");
    printf("%-5s %-12s %-10s %-10s\n", "Day", "Temperature(°C)", "Humidity(%)", "Condition");
    printf("---------------------------------------------------\n");

    for (int i = 0; i < days; i++) {
        printf("%-5d %-12d %-10d %-10s\n", forecast[i].day, forecast[i].temperature, forecast[i].humidity, forecast[i].condition);
    }
    printf("---------------------------------------------------\n");
}

float calculate_average_temperature(const Weather* forecast, int days) {
    float total_temp = 0;
    for (int i = 0; i < days; i++) {
        total_temp += forecast[i].temperature;
    }
    return total_temp / days;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Weather forecast[MAX_DAYS];
    
    generate_weather(forecast, MAX_DAYS);
    print_weather(forecast, MAX_DAYS);

    float average_temp = calculate_average_temperature(forecast, MAX_DAYS);
    printf("Average Temperature over %d days: %.2f °C\n", MAX_DAYS, average_temp);
    
    printf("\nWould you like to see the forecast for another set of days? (y/n): ");
    char choice;
    while (scanf(" %c", &choice) && (choice == 'y' || choice == 'Y')) {
        printf("Enter number of days (1 to 30): ");
        int days;
        scanf("%d", &days);
        if (days < 1 || days > 30) {
            printf("Invalid input! Please enter a value between 1 and 30.\n");
            continue;
        }
        generate_weather(forecast, days);
        print_weather(forecast, days);
        float average_temp = calculate_average_temperature(forecast, days);
        printf("Average Temperature over %d days: %.2f °C\n", days, average_temp);
        printf("\nWould you like to see the forecast for another set of days? (y/n): ");
    }

    printf("Thank you for using the Weather Simulation Program!\n");
    return 0;
}