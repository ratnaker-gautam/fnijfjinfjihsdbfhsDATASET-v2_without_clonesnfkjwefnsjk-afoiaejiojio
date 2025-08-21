//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAY_LENGTH 24
#define DAY_NIGHT 8

typedef struct {
    int day;
    int night;
} day_night_t;

day_night_t current_time;

void update_time() {
    current_time.day += 60;
    if (current_time.day >= DAY_LENGTH) {
        current_time.day = 0;
        current_time.night += 60;
    }
}

void print_time() {
    if (current_time.day > 0) {
        printf("It's a beautiful day! The sun is shining brightly and the birds are singing their sweet melodies.\n");
    } else if (current_time.night > 0) {
        printf("It's a dark and stormy night! The wind is howling and the rain is pouring down.\n");
    }
}

void simulate_weather() {
    int weather = rand() % 3;
    if (weather == 0) {
        printf("It's a sunny day! The sky is clear and the temperature is just right.\n");
    } else if (weather == 1) {
        printf("It's a rainy day! The sky is gray and the wind is blowing hard.\n");
    } else {
        printf("It's a cloudy day! The sky is overcast and the temperature is just right.\n");
    }
}

int main() {
    srand(time(NULL));
    current_time.day = 0;
    current_time.night = 0;

    while (1) {
        update_time();
        simulate_weather();
        print_time();
    }

    return 0;
}