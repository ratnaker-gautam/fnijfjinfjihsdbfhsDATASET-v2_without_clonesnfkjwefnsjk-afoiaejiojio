//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 30
#define MAX_TEMP 35
#define MIN_TEMP -10
#define WEATHER_TYPES 4

typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY
} Weather;

const char *weather_type_names[] = {
    "Sunny",
    "Cloudy",
    "Rainy",
    "Snowy"
};

typedef struct {
    int day;
    int temperature;
    Weather weather;
} WeatherDay;

void generate_weather(WeatherDay *forecast) {
    for (int i = 0; i < DAYS; i++) {
        forecast[i].day = i + 1;
        forecast[i].temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        forecast[i].weather = rand() % WEATHER_TYPES;
    }
}

void print_forecast(const WeatherDay *forecast) {
    printf("Weather Forecast for 30 Days:\n");
    printf("Day\tTemperature\tWeather\n");
    printf("------------------------------------\n");
    
    for (int i = 0; i < DAYS; i++) {
        printf("%d\t%d°C\t\t%s\n", forecast[i].day, forecast[i].temperature, weather_type_names[forecast[i].weather]);
    }
}

void analyze_weather(const WeatherDay *forecast) {
    int sunny_count = 0, cloudy_count = 0, rainy_count = 0, snowy_count = 0;
    int temp_sum = 0;

    for (int i = 0; i < DAYS; i++) {
        switch (forecast[i].weather) {
            case SUNNY: sunny_count++; break;
            case CLOUDY: cloudy_count++; break;
            case RAINY: rainy_count++; break;
            case SNOWY: snowy_count++; break;
        }
        temp_sum += forecast[i].temperature;
    }

    float avg_temp = (float)temp_sum / DAYS;
    printf("\nWeather Analysis:\n");
    printf("Sunny days: %d\n", sunny_count);
    printf("Cloudy days: %d\n", cloudy_count);
    printf("Rainy days: %d\n", rainy_count);
    printf("Snowy days: %d\n", snowy_count);
    printf("Average Temperature: %.2f°C\n", avg_temp);
}

void save_to_file(const WeatherDay *forecast) {
    FILE *file = fopen("weather_forecast.txt", "w");
    if (!file) {
        perror("Error opening file");
        return;
    }

    for (int i = 0; i < DAYS; i++) {
        fprintf(file, "Day %d: %d°C, %s\n", 
                forecast[i].day, 
                forecast[i].temperature, 
                weather_type_names[forecast[i].weather]);
    }

    fclose(file);
    printf("Weather data saved to weather_forecast.txt\n");
}

int main() {
    srand(time(0));
    WeatherDay forecast[DAYS];

    generate_weather(forecast);
    print_forecast(forecast);
    analyze_weather(forecast);
    save_to_file(forecast);

    return 0;
}