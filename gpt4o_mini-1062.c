//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_NAME_LENGTH 30
#define MAX_MESSAGE_LENGTH 100
#define MAX_FLIGHT_PATH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    int distance;
} Planet;

void init_planets(Planet planets[], int count);
void display_planet(Planet planet);
void romantic_mission(Planet destination);
void space_love_story();

int main() {
    srand(time(NULL));
    space_love_story();
    return 0;
}

void space_love_story() {
    Planet planets[MAX_PLANETS];
    int chosen_planet;

    printf("Welcome to the Cosmic Romance Adventure!\n");
    printf("As you board your starship, your heart races with excitement.\n");

    init_planets(planets, MAX_PLANETS);

    printf("\nHere are the planets you can visit:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        display_planet(planets[i]);
    }

    printf("Choose your destination by entering the planet number (0 to %d): ", MAX_PLANETS - 1);
    scanf("%d", &chosen_planet);

    if (chosen_planet >= 0 && chosen_planet < MAX_PLANETS) {
        romantic_mission(planets[chosen_planet]);
    } else {
        printf("Invalid choice! Your heart feels heavy as you drift aimlessly through the stars.\n");
    }
}

void init_planets(Planet planets[], int count) {
    const char* names[] = {
        "Venus", "Elysium", "Lunaria", "Serenadia", "Auroria"
    };
    
    const char* messages[] = {
        "The warmth of love ignites amidst the stars.",
        "A paradise where dreams and reality intertwine.",
        "Whispers of love dance in the lunar breeze.",
        "A serenade sung by cosmic lovers in the night sky.",
        "Where every sunrise reflects the beauty of your beloved."
    };

    for (int i = 0; i < count; i++) {
        strncpy(planets[i].name, names[i], MAX_NAME_LENGTH);
        strncpy(planets[i].message, messages[i], MAX_MESSAGE_LENGTH);
        planets[i].distance = (rand() % 100) + 1; // Random distance between 1 and 100 light years
    }
}

void display_planet(Planet planet) {
    printf("Planet %s: %d light years away. Message: %s\n", planet.name, planet.distance, planet.message);
}

void romantic_mission(Planet destination) {
    printf("\nSetting course for %s...\n", destination.name);
    printf("Distance: %d light years\n", destination.distance);
    printf("As you journey through the endless void, your heart charges with hope.\n");
    printf("Sailing through the cosmos, you ponder the tales of love that await you.\n");
    
    for (int i = 0; i < 3; i++) {
        printf("Traveling...\n");
        sleep(1);
    }

    printf("You have arrived at %s!\n", destination.name);
    printf("The atmosphere is charged with love, and your heart whispers tales of romance.\n");
    printf("You behold a magnificent celestial display, a cosmic ballet of lights, reminding you of cherished moments.\n");
    printf("The planet's message to you: \"%s\"\n", destination.message);
    printf("You step down from your starship, ready to unleash the feelings you’ve harbored.\n");
    printf("In the silence of the night, you find a waiting heart, a kindred spirit, among the stars.\n");
    printf("As you embrace under the celestial glow, the cosmos sings with joy, encapsulating your love story in eternity.\n");
}