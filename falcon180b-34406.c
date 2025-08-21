//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define DROPS 500

enum weather {
    CLEAR = 0,
    CLOUDY = 1,
    RAINY = 2,
    STORMY = 3
};

void init_weather(enum weather weather) {
    printf("\nInitializing weather...\n");
    switch (weather) {
        case CLEAR:
            printf("The sky is clear and blue.\n");
            break;
        case CLOUDY:
            printf("The sky is covered with clouds.\n");
            break;
        case RAINY:
            printf("It's raining outside.\n");
            break;
        case STORMY:
            printf("A storm is approaching!\n");
            break;
    }
}

void simulate_weather(enum weather weather, int duration) {
    printf("\nSimulating %s weather for %d seconds...\n",
        weather == CLEAR? "clear" :
        weather == CLOUDY? "cloudy" :
        weather == RAINY? "rainy" : "stormy",
        duration);

    int i;
    for (i = 0; i < duration; i++) {
        system("clear");
        printf("\rSimulation progress: [");
        int j;
        for (j = 0; j < WIDTH - 11; j++) {
            printf("=");
        }
        printf(">");
        fflush(stdout);
        usleep(100000);
    }

    printf("\n\n");
}

void generate_raindrops(int num_drops) {
    printf("\nGenerating %d raindrops...\n", num_drops);
    int i;
    for (i = 0; i < num_drops; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        printf("\033[H\033[2J");
        printf("\033[0;0H");
        printf("\033[1;1H");
        printf("\033[1;%dH", y);
        printf("\033[0;%dH", x);
        printf("*");
        fflush(stdout);
        usleep(100000);
    }
}

int main() {
    srand(time(NULL));

    enum weather weather = CLEAR;
    int duration = 10;

    init_weather(weather);
    simulate_weather(weather, duration);

    switch (weather) {
        case CLEAR:
            generate_raindrops(DROPS);
            break;
        case RAINY:
            generate_raindrops(DROPS);
            break;
        case STORMY:
            generate_raindrops(DROPS * 2);
            break;
    }

    return 0;
}