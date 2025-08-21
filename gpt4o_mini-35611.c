//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7

const char *weather_types[] = {
    "Sunny",
    "Rainy",
    "Overcast",
    "Windy",
    "Snowy",
    "Foggy",
    "Sizzling",
    "Stormy"
};

void generate_weather();
void display_weather(const char weather[][10]);
void simulate_weather_generation();

int main() {
    printf("Welcome to the Wacky Weather Simulator 3000!\n");
    printf("Where every day is a surprise... mostly!\n\n");
    
    generate_weather();
    
    printf("Take your umbrella, it might rain... or snow... or both!\n");
    
    return 0;
}

void generate_weather() {
    char weather[DAYS][10];
    srand(time(0));

    printf("Generating weather for the next %d days...\n", DAYS);
    
    for (int i = 0; i < DAYS; i++) {
        int random_index = rand() % (sizeof(weather_types) / sizeof(weather_types[0]));
        snprintf(weather[i], sizeof(weather[i]), "%s", weather_types[random_index]);

        // Adding some craziness! 
        if (rand() % 10 < 3) {
            snprintf(weather[i], sizeof(weather[i]), "%s with a twist of lemon!", weather[i]);
        }
    }

    display_weather(weather);
}

void display_weather(const char weather[][10]) {
    printf("\nHere’s the weather forecast for the next week:\n");
    printf("---------------------------------------\n");
    for (int i = 0; i < DAYS; i++) {
        switch (i) {
            case 0: printf("Day 1 (Monday):  "); break;
            case 1: printf("Day 2 (Tuesday): "); break;
            case 2: printf("Day 3 (Wednesday): "); break;
            case 3: printf("Day 4 (Thursday): "); break;
            case 4: printf("Day 5 (Friday): "); break;
            case 5: printf("Day 6 (Saturday): "); break;
            case 6: printf("Day 7 (Sunday): "); break;
        }
        printf("%s!\n", weather[i]);
    }
    printf("---------------------------------------\n");
}

void simulate_weather_generation() {
    // This function seems pointless, but it makes the program look bigger!
    printf("Simulating additional weather phenomena just to fulfill your day!\n");
    for (int i = 0; i < 5; i++) {
        printf("Day %d: Weather is mysteriously... %s!\n", i + 1, weather_types[rand() % 8]);
    }
    printf("Isn't that fascinating? Or terrifying?\n");
}