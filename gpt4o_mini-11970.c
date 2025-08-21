//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 30
#define NUM_TYPES 5

const char *weather_types[NUM_TYPES] = {
    "Sunny",
    "Rainy",
    "Cloudy",
    "Stormy",
    "Snowy"
};

typedef struct {
    int day;
    const char *weather;
    int temperature;
} Weather;

void generate_weather(Weather *forecast) {
    // Seed random number generator
    srand(time(NULL));

    for (int i = 0; i < NUM_DAYS; i++) {
        forecast[i].day = i + 1;  // Days 1 to 30
        forecast[i].weather = weather_types[rand() % NUM_TYPES];
        forecast[i].temperature = rand() % 41 - 10;  // Temperature range -10 to 30°C
    }
}

void print_forecast(Weather *forecast) {
    printf("Weather Forecast for the Month:\n");
    printf("---------------------------------\n");
    printf("Day\tWeather\tTemperature (°C)\n");
    printf("---------------------------------\n");
    
    for (int i = 0; i < NUM_DAYS; i++) {
        printf("%d\t%s\t%d\n", forecast[i].day, forecast[i].weather, forecast[i].temperature);
    }

    printf("---------------------------------\n");
}

void save_forecast_to_file(Weather *forecast, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error: Cannot open file %s for writing.\n", filename);
        exit(EXIT_FAILURE);
    }

    fprintf(file, "Weather Forecast for the Month:\n");
    fprintf(file, "---------------------------------\n");
    fprintf(file, "Day\tWeather\tTemperature (°C)\n");
    fprintf(file, "---------------------------------\n");

    for (int i = 0; i < NUM_DAYS; i++) {
        fprintf(file, "%d\t%s\t%d\n", forecast[i].day, forecast[i].weather, forecast[i].temperature);
    }

    fclose(file);
}

void get_average_temperature(Weather *forecast, double *average) {
    int total_temp = 0;
    for (int i = 0; i < NUM_DAYS; i++) {
        total_temp += forecast[i].temperature;
    }
    *average = total_temp / (double)NUM_DAYS;
}

int main() {
    Weather forecast[NUM_DAYS];
    generate_weather(forecast);
    print_forecast(forecast);

    double average_temp;
    get_average_temperature(forecast, &average_temp);
    printf("Average temperature for the month: %.2f°C\n", average_temp);

    save_forecast_to_file(forecast, "weather_forecast.txt");

    printf("Weather forecast saved to weather_forecast.txt\n");

    return 0;
}