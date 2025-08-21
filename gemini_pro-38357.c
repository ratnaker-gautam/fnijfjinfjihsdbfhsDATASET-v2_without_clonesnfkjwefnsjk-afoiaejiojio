//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROMEO "Romeo"
#define JULIET "Juliet"

typedef enum {
    SUN,
    RAIN,
    SNOW,
    STORM
} weather_t;

typedef struct {
    char *name;
    weather_t weather;
    int temperature;
} person_t;

person_t romeo = { ROMEO, SUN, 20 };
person_t juliet = { JULIET, RAIN, 15 };

void weather_update(person_t *person) {
    int r = rand() % 4;
    person->weather = r;
}

void temperature_update(person_t *person) {
    int r = rand() % 10;
    person->temperature += r;
}

void print_weather(person_t *person) {
    switch (person->weather) {
        case SUN:
            printf("%s is enjoying the sun.\n", person->name);
            break;
        case RAIN:
            printf("%s is getting wet in the rain.\n", person->name);
            break;
        case SNOW:
            printf("%s is playing in the snow.\n", person->name);
            break;
        case STORM:
            printf("%s is taking shelter from the storm.\n", person->name);
            break;
    }
}

int main() {
    srand(time(NULL));

    while (1) {
        weather_update(&romeo);
        weather_update(&juliet);
        temperature_update(&romeo);
        temperature_update(&juliet);

        print_weather(&romeo);
        print_weather(&juliet);

        printf("\n");
    }

    return 0;
}