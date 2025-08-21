//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 30
#define TEMP_MIN -10
#define TEMP_MAX 35
#define PRECIP_MIN 0
#define PRECIP_MAX 100

typedef struct {
    int day;
    float temperature; // in Celsius
    float precipitation; // in millimeters
    char condition[20]; // weather condition (e.g., sunny, rainy)
} WeatherData;

void generate_weather(WeatherData *data) {
    for (int i = 0; i < NUM_DAYS; i++) {
        data[i].day = i + 1;
        
        // Generate random temperature
        data[i].temperature = (rand() % (TEMP_MAX - TEMP_MIN + 1)) + TEMP_MIN;

        // Generate random precipitation
        data[i].precipitation = (rand() % (PRECIP_MAX - PRECIP_MIN + 1)) + PRECIP_MIN;

        // Assign weather conditions based on temperature and precipitation
        if (data[i].precipitation > 50) {
            snprintf(data[i].condition, sizeof(data[i].condition), "Rainy");
        } else if (data[i].temperature > 25) {
            snprintf(data[i].condition, sizeof(data[i].condition), "Sunny");
        } else if (data[i].temperature < 0) {
            snprintf(data[i].condition, sizeof(data[i].condition), "Snowy");
        } else {
            snprintf(data[i].condition, sizeof(data[i].condition), "Cloudy");
        }
    }
}

void display_weather(const WeatherData *data) {
    printf("Day\tTemperature (°C)\tPrecipitation (mm)\tCondition\n");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < NUM_DAYS; i++) {
        printf("%d\t%.1f\t\t\t%.1f\t\t\t%s\n",
               data[i].day, data[i].temperature, 
               data[i].precipitation, 
               data[i].condition);
    }
}

void save_weather_to_file(const WeatherData *data, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s for writing\n", filename);
        return;
    }

    fprintf(file, "Day,Temperature (°C),Precipitation (mm),Condition\n");
    for (int i = 0; i < NUM_DAYS; i++) {
        fprintf(file, "%d,%.1f,%.1f,%s\n",
                data[i].day, data[i].temperature, 
                data[i].precipitation, 
                data[i].condition);
    }

    fclose(file);
    printf("Weather data saved to %s\n", filename);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    WeatherData weather[NUM_DAYS];
    generate_weather(weather);
    display_weather(weather);

    char filename[50];
    printf("Enter the filename to save data (e.g., weather_data.csv): ");
    scanf("%s", filename);
    save_weather_to_file(weather, filename);

    return 0;
}