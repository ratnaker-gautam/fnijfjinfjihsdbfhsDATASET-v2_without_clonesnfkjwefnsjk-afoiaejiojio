//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 10
#define MAX_TEMPERATURE 40
#define MIN_TEMPERATURE -10

typedef enum { SUNNY, CLOUDY, RAINY, SNOWY, WINDY } WeatherCondition;

const char* weather_names[] = { "Sunny", "Cloudy", "Rainy", "Snowy", "Windy" };

typedef struct {
    int day;
    int temperature;
    WeatherCondition condition;
} Weather;

Weather generate_weather(int day) {
    Weather w;
    w.day = day;
    w.temperature = rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1) + MIN_TEMPERATURE;
    w.condition = rand() % 5;
    return w;
}

void print_weather_report(Weather weather[]) {
    printf("  Weather Simulation Report\n");
    printf(" ---------------------------\n");
    for (int i = 0; i < MAX_DAYS; i++) {
        printf(" Day %2d: Temperature: %3d°C  | Condition: %s\n",
               weather[i].day,
               weather[i].temperature,
               weather_names[weather[i].condition]);
    }
    printf(" ---------------------------\n");
}

void save_weather_to_file(Weather weather[]) {
    FILE *file = fopen("weather_report.txt", "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing.\n");
        exit(EXIT_FAILURE);
    }
    
    fprintf(file, "  Weather Simulation Report\n");
    fprintf(file, " ---------------------------\n");
    for (int i = 0; i < MAX_DAYS; i++) {
        fprintf(file, " Day %2d: Temperature: %3d°C  | Condition: %s\n",
                weather[i].day,
                weather[i].temperature,
                weather_names[weather[i].condition]);
    }
    fprintf(file, " ---------------------------\n");
    fclose(file);
    printf("Weather report saved to weather_report.txt\n");
}

void show_welcome_message() {
    printf("  Welcome to the Atmospheric Symphony!\n");
    printf("  Where the skies and temperatures dance!\n\n");
}

int main() {
    srand(time(NULL));
    Weather weather[MAX_DAYS];

    show_welcome_message();
    
    for (int i = 0; i < MAX_DAYS; i++) {
        weather[i] = generate_weather(i + 1);
    }

    print_weather_report(weather);
    save_weather_to_file(weather);

    return 0;
}