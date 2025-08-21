//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CLEAR_DAY "\u2600" // ☀ (sun)
#define CLOUDY "\u2601" // ☁ (cloud)
#define RAIN "\u2614" // ☔ (umbrella)
#define SNOW "\u2744" // ❄ (snowflake)

typedef struct Weather {
    char* condition;
    char* emoji;
} Weather;

Weather create_weather(char* condition, char* emoji) {
    Weather w;
    w.condition = condition;
    w.emoji = emoji;
    return w;
}

void display_weather(Weather w) {
    printf("Weather Condition: %s %s\n", w.condition, w.emoji);
}

Weather generate_weather() {
    int random_condition = rand() % 4;

    switch (random_condition) {
        case 0:
            return create_weather("Clear Day", CLEAR_DAY);
        case 1:
            return create_weather("Cloudy", CLOUDY);
        case 2:
            return create_weather("Rainy", RAIN);
        case 3:
            return create_weather("Snowy", SNOW);
        default:
            return create_weather("Unknown", "❓");
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    int hours = 24; // Simulate weather for 24 hours

    printf("Weather Simulation\n");
    printf("===================\n");
    
    for (int hour = 0; hour < hours; hour++) {
        printf("Hour %02d: ", hour);
        Weather currentWeather = generate_weather();
        display_weather(currentWeather);
    }
    
    printf("===================\n");
    printf("End of Simulation\n");

    return 0;
}