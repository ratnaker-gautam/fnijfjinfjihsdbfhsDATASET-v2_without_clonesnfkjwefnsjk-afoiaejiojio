//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7

const char *weather_conditions[] = {
    "sunny",
    "cloudy",
    "rainy",
    "stormy",
    "windy",
    "sleet",
    "misty"
};

const char *romantic_descriptions[] = {
    "The sun kisses the meadow, life awakens in vibrant colors.",
    "Clouds embrace the heavens, cradling the dreams we dare to whisper.",
    "Raindrops, like tears of joy, dance upon the petals of our love.",
    "Lightning flashes, a fierce passion igniting the night sky.",
    "The wind carries your laughter like an unforgotten melody.",
    "Sleet gently falls, a serenade for two hearts finding warmth.",
    "Misty mornings weave a tapestry of secrets and silent promises."
};

void generate_weather_forecast(char forecast[DAYS][20]) {
    srand(time(0)); // Seed the random number generator
    for (int i = 0; i < DAYS; ++i) {
        int random_condition = rand() % (sizeof(weather_conditions) / sizeof(weather_conditions[0]));
        snprintf(forecast[i], 20, "%s", weather_conditions[random_condition]);
    }
}

void print_forecast(char forecast[DAYS][20]) {
    printf("A Romantic Week of Weather: \n\n");
    for (int i = 0; i < DAYS; ++i) {
        printf("Day %d: %s\n", i + 1, forecast[i]);
    }
    printf("\n");
}

void print_romantic_descriptions(char forecast[DAYS][20]) {
    printf("And here are the poetic musings inspired by the weather:\n\n");
    for (int i = 0; i < DAYS; ++i) {
        if (strcmp(forecast[i], "sunny") == 0) {
            printf("Day %d: %s\n", i + 1, romantic_descriptions[0]);
        } else if (strcmp(forecast[i], "cloudy") == 0) {
            printf("Day %d: %s\n", i + 1, romantic_descriptions[1]);
        } else if (strcmp(forecast[i], "rainy") == 0) {
            printf("Day %d: %s\n", i + 1, romantic_descriptions[2]);
        } else if (strcmp(forecast[i], "stormy") == 0) {
            printf("Day %d: %s\n", i + 1, romantic_descriptions[3]);
        } else if (strcmp(forecast[i], "windy") == 0) {
            printf("Day %d: %s\n", i + 1, romantic_descriptions[4]);
        } else if (strcmp(forecast[i], "sleet") == 0) {
            printf("Day %d: %s\n", i + 1, romantic_descriptions[5]);
        } else if (strcmp(forecast[i], "misty") == 0) {
            printf("Day %d: %s\n", i + 1, romantic_descriptions[6]);
        }
    }
}

int main() {
    char forecast[DAYS][20];
    generate_weather_forecast(forecast);
    print_forecast(forecast);
    print_romantic_descriptions(forecast);

    // Adding a closing note
    printf("As the days pass and seasons change,\n");
    printf("May we always find beauty in the weather of our lives.\n");
    
    return 0;
}