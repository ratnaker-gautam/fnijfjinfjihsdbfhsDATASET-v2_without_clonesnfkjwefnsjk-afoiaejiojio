//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_DAYS 7
#define MAX_TEMPERATURE 40
#define MIN_TEMPERATURE -10

const char *conditions[] = {"Sunny", "Cloudy", "Rainy", "Stormy", "Snowy", "Foggy"};

typedef struct {
    int day;
    int temperature;
    char *condition;
} WeatherDay;

WeatherDay generate_weather(int day) {
    WeatherDay wd;
    wd.day = day;
    
    // Simulating temperature variation
    wd.temperature = rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1) + MIN_TEMPERATURE;
    
    // Simulating weather conditions  
    int index = rand() % (sizeof(conditions) / sizeof(conditions[0]));
    wd.condition = (char *)conditions[index];
    
    return wd;
}

void print_weather_forecast(WeatherDay forecast[MAX_DAYS]) {
    printf("Weather forecast for the next %d days:\n", MAX_DAYS);
    printf("Day\tTemperature (°C)\tCondition\n");
    printf("--------------------------------------------------\n");
    
    for (int i = 0; i < MAX_DAYS; i++) {
        printf("%d\t%d\t\t\t%s\n", forecast[i].day, forecast[i].temperature, forecast[i].condition);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    WeatherDay forecast[MAX_DAYS];

    for (int i = 0; i < MAX_DAYS; i++) {
        forecast[i] = generate_weather(i + 1);
    }

    print_weather_forecast(forecast);

    printf("\nWould you like to simulate another week? (y/n): ");    
    char choice;
    while ((choice = getchar()) != 'n') {
        if (choice == 'y') {
            for (int i = 0; i < MAX_DAYS; i++) {
                forecast[i] = generate_weather(i + 1);
            }
            print_weather_forecast(forecast);
        } else {
            printf("\nPlease enter 'y' or 'n': ");
        }
        printf("\nWould you like to simulate another week? (y/n): ");
    }

    printf("Exiting the weather simulation. Stay tuned!\n");
    return 0;
}