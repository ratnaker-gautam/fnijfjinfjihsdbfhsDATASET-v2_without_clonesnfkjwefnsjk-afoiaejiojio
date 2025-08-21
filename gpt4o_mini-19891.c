//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SUNNY 0
#define RAINY 1
#define CLOUDY 2
#define WINDY 3
#define SNOWY 4

const char *weather_description[] = {
    "It's a bright and shiny day! Perfect for getting lost in a cornfield!",
    "Hold onto your umbrellas! It's raining cats and dogs! (And maybe a few squirrels)",
    "Clouds are out. Not too bad, but I'm still considering using some sunscreen.",
    "Look out! It's getting windy! I hope your hat doesn't fly away like my career!",
    "Snow time! The ground is looking like a giant cupcake - delicious but cold!"
};

void generate_weather_report() {
    int weather = rand() % 5; // Randomly choose a weather condition
    printf("Weather Report: %s\n", weather_description[weather]);
}

void funny_weather_forecast() {
    printf("Welcome to the Most Confused Weather Channel!\n");
    printf("Forecasting your day like a squirrel on espresso...\n");

    // Get the time to simulate daily weather reports
    time_t t;
    srand((unsigned) time(&t));

    for (int day = 1; day <= 7; day++) {
        printf("Day %d: ", day);
        generate_weather_report();
        
        switch (rand() % 5) {
            case SUNNY:
                printf("Don’t forget your sunglasses! Unless you’re a vampire.\n\n");
                break;
            case RAINY:
                printf("Remember, if you step in a puddle, you're basically a swimmer now!\n\n");
                break;
            case CLOUDY:
                printf("It’s a perfect day for ensuring your dark thoughts can stay hidden.\n\n");
                break;
            case WINDY:
                printf("You might want to engage in some karate moves to keep your balance!\n\n");
                break;
            case SNOWY:
                printf("Time to build a snowman! But remember to give him a personality!\n\n");
                break;
            default:
                printf("Oops, did I say anything? That's just my poetic side kicking in!\n\n");
                break;
        }
    }

    printf("Remember, the weather is like a box of chocolates. You never know what you’re gonna get!\n");
    printf("But sometimes it feels like you get the one with raisins...\n");
}

int main() {
    funny_weather_forecast();
    return 0;
}