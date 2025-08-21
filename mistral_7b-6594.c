//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SKIES_COUNT 3
#define WEATHERS_COUNT 3

typedef struct {
    char name[10];
    int weather;
} Sky;

typedef enum { SUNNY, RAINY, CLOUDY } Weather;

Sky skies[SKIES_COUNT];

void create_skies(void) {
    for (int i = 0; i < SKIES_COUNT; ++i) {
        strcpy(skies[i].name, "The ");
        switch (i) {
            case 0:
                strcat(skies[i].name, "Blue");
                break;
            case 1:
                strcat(skies[i].name, "Grey");
                break;
            case 2:
                strcat(skies[i].name, "Red");
                break;
        }
        skies[i].weather = -1;
    }
}

Weather get_weather(void) {
    int random = rand() % WEATHERS_COUNT;
    switch (random) {
        case 0:
            return SUNNY;
        case 1:
            return RAINY;
        case 2:
            return CLOUDY;
    }
}

void update_sky(Sky* sky) {
    switch (sky->weather) {
        case SUNNY:
            printf("%s is %s.\n", sky->name, "shining brightly");
            sky->weather = CLOUDY;
            break;
        case RAINY:
            printf("%s is %s.\n", sky->name, "pouring rain");
            sky->weather = SUNNY;
            break;
        case CLOUDY:
            printf("%s is %s.\n", sky->name, "covered in clouds");
            sky->weather = RAINY;
            break;
    }
}

int main(void) {
    srand(time(NULL));
    create_skies();

    for (int i = 0; i < 5; ++i) {
        int index = rand() % SKIES_COUNT;
        update_sky(&skies[index]);
        printf("%d: ", i);
        printf("%s\n", skies[index].name);
    }

    return 0;
}