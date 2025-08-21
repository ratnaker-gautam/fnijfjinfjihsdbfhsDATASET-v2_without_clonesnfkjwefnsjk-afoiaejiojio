//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DAYS_IN_WEEK 7
#define WEATHER_TYPES 5

const char* weather_conditions[WEATHER_TYPES] = {
    "Sunny",
    "Cloudy",
    "Rainy",
    "Windy",
    "Snowy"
};

void generate_weather(char week_weather[DAYS_IN_WEEK][20]) {
    srand(time(0)); // Seed the random number generator
    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        int random_index = rand() % WEATHER_TYPES;
        strcpy(week_weather[i], weather_conditions[random_index]);
    }
}

void display_weather(const char week_weather[DAYS_IN_WEEK][20]) {
    printf("Weather Simulation for the Week:\n");
    printf("================================\n");
    const char* days_of_week[DAYS_IN_WEEK] = {
        "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"
    };

    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        printf("%s: %s\n", days_of_week[i], week_weather[i]);
    }

    printf("================================\n");
}

void weather_report(const char week_weather[DAYS_IN_WEEK][20]) {
    int sunny_count = 0, cloudy_count = 0, rainy_count = 0, windy_count = 0, snowy_count = 0;

    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        if (strcmp(week_weather[i], "Sunny") == 0) sunny_count++;
        else if (strcmp(week_weather[i], "Cloudy") == 0) cloudy_count++;
        else if (strcmp(week_weather[i], "Rainy") == 0) rainy_count++;
        else if (strcmp(week_weather[i], "Windy") == 0) windy_count++;
        else if (strcmp(week_weather[i], "Snowy") == 0) snowy_count++;
    }

    printf("Weekly Weather Report:\n");
    printf("Sunny Days: %d\n", sunny_count);
    printf("Cloudy Days: %d\n", cloudy_count);
    printf("Rainy Days: %d\n", rainy_count);
    printf("Windy Days: %d\n", windy_count);
    printf("Snowy Days: %d\n", snowy_count);
}

int main() {
    char week_weather[DAYS_IN_WEEK][20];

    generate_weather(week_weather);
    display_weather(week_weather);
    weather_report(week_weather);

    return 0;
}