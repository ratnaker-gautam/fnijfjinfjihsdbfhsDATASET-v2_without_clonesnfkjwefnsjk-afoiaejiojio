//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SPACE_STARS 100

const char *planetNames[] = {
    "Zyphor", "Quindar", "Blorg", "Glimmeron", "Kaleidoswift",
    "Mephisto", "Altriflux", "Nebulon", "Sparklon", "Lunabloom"
};

typedef struct {
    char name[20];
    float distance;
    int inhabitants;
} Planet;

void initializeObservation();
void displayPlanets(Planet planets[], int count);
void alienEncounter();
void cosmicJourney();
void oraclesWisdom();

int main() {
    srand(time(NULL)); // Seed for random number generation
    initializeObservation();

    while (1) {
        cosmicJourney();
    }

    return 0;
}

void initializeObservation() {
    printf("Gazing at the stars, where framework of dreams melds into reality...\n");
    printf("Preparation for a surreal adventure across the cosmos awaits.\n");
}

void displayPlanets(Planet planets[], int count) {
    printf("\n== Cosmic Atlas of Planetary Wonders ==\n");
    for (int i = 0; i < count; i++) {
        printf("Planet: %s | Distance: %.2f light years | Inhabitants: %d\n", 
                planets[i].name, planets[i].distance, planets[i].inhabitants);
    }
    printf("========================================\n");
}

void alienEncounter() {
    printf("A shimmering portal opens, revealing **Aliens of Variegated Geometry**...\n");
    printf("They perform a symphony of lights whirling through the void, beckoning you.\n");
}

void cosmicJourney() {
    Planet planets[SPACE_STARS];
    int count = sizeof(planets) / sizeof(planets[0]);

    for (int i = 0; i < count; i++) {
        sprintf(planets[i].name, "%s", planetNames[rand() % 10]);
        planets[i].distance = (float)(rand() % 100) + 1.0; // Random distance between 1 and 100
        planets[i].inhabitants = rand() % 10000; // Random inhabitants
    }

    displayPlanets(planets, count);

    int event = rand() % 5;
    switch (event) {
        case 0:
            alienEncounter();
            break;
        case 1:
            oraclesWisdom();
            break;
        case 2:
            printf("Galactic winds whisper secrets of forgotten realms...\n");
            break;
        case 3:
            printf("You are momentarily hypnotized by a constellation that sings...\n");
            break;
        case 4:
            printf("Time bends, and you drift into a moment of eternal reflection...\n");
            break;
        default:
            break;
    }

    printf("The stars fade into twilight, signaling the end of another cosmic escapade...\n\n");
}

void oraclesWisdom() {
    printf("The Oracle of the Void emerges, her voice as ephemeral as stardust...\n");
    printf("She speaks: 'In the tangled branches of fate, where possibilities converge, \n");
    printf("one must navigate with courage, for whims of chance are but shadows cast by our dreams.'\n");
}