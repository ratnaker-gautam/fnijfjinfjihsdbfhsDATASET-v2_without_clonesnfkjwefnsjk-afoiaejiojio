//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7

const char *weather_conditions[] = {
    "Sunny",
    "Rainy",
    "Cloudy",
    "Windy",
    "Stormy",
    "Snowy",
    "Foggy"
};

void display_forecast(const char *day, const char *condition) {
    printf("Weather on %s: %s! 🌞\n", day, condition);
    if (condition == weather_conditions[0]) {
        printf("It's a great day to go outside and enjoy the sun!\n");
    } else if (condition == weather_conditions[1]) {
        printf("Don't forget your umbrella! ☔️\n");
    } else if (condition == weather_conditions[2]) {
        printf("It's a cozy day for a warm cup of coffee! ☕️\n");
    } else if (condition == weather_conditions[3]) {
        printf("Hold onto your hats! 🌬️\n");
    } else if (condition == weather_conditions[4]) {
        printf("Stay safe and warm during the storm! ⛈️\n");
    } else if (condition == weather_conditions[5]) {
        printf("Time for some snowball fights! ❄️☃️\n");
    } else if (condition == weather_conditions[6]) {
        printf("Things might be a bit unclear out there! Stay cautious! 🌫️\n");
    }
}

void generate_weather_forecast() {
    const char *days_of_week[DAYS] = {
        "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"
    };

    srand(time(NULL)); // Seed the random number generator

    printf("🌈 Weekly Weather Forecast 🌈\n");
    printf("-----------------------------\n");
    
    for (int i = 0; i < DAYS; i++) {
        int random_index = rand() % (sizeof(weather_conditions) / sizeof(weather_conditions[0]));
        display_forecast(days_of_week[i], weather_conditions[random_index]);
        printf("-----------------------------\n");
    }
}

int main() {
    printf("🎉 Welcome to the Happy Weather Simulator! 🎉\n");
    generate_weather_forecast();
    printf("✨ Have a great week ahead! ✨\n");
    return 0;
}