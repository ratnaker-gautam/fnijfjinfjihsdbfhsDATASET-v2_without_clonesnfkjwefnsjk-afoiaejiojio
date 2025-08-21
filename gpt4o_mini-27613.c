//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7

const char* weather_conditions[] = {
    "Sunny ☀️",
    "Cloudy ☁️",
    "Rainy 🌧️",
    "Snowy ❄️",
    "Windy 🌬️",
    "Stormy ⛈️"
};

const char* cheerful_messages[] = {
    "What a lovely day to be outside!",
    "Perfect weather for a walk in the park!",
    "Don't forget your umbrella today!",
    "Who wants to build a snowman?",
    "Hold onto your hats, it's windy out there!",
    "Better stay indoors and enjoy a cup of cocoa!"
};

// Function to generate a random weather condition
const char* generate_weather() {
    int index = rand() % (sizeof(weather_conditions) / sizeof(weather_conditions[0]));
    return weather_conditions[index];
}

// Function to get a cheerful message based on weather
const char* get_message(const char* weather) {
    if (weather == weather_conditions[0]) {
        return cheerful_messages[0];
    } else if (weather == weather_conditions[1]) {
        return cheerful_messages[1];
    } else if (weather == weather_conditions[2]) {
        return cheerful_messages[2];
    } else if (weather == weather_conditions[3]) {
        return cheerful_messages[3];
    } else if (weather == weather_conditions[4]) {
        return cheerful_messages[4];
    } else {
        return cheerful_messages[5];
    }
}

// Function to print the weather for each day
void print_weekly_weather() {
    printf("🌈 Weekly Weather Forecast 🌈\n");
    printf("---------------------------\n");
    
    for (int day = 1; day <= DAYS_IN_WEEK; day++) {
        const char* weather = generate_weather();
        const char* message = get_message(weather);
        
        printf("Day %d: %s\n", day, weather);
        printf("         %s\n", message);
        printf("---------------------------\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    print_weekly_weather();
    
    printf("Stay cheerful and enjoy your week ahead! 🌟\n");

    return 0;
}