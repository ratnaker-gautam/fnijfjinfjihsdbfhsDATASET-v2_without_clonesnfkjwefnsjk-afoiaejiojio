//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

// Function Prototypes
void set_mood(int);
void turn_on_lights(int);
void play_music(int);
void cook_dinner(int);

int main() {
    // Set the mood
    set_mood(3);
    
    // Turn on the lights
    turn_on_lights(2);
    
    // Play some music
    play_music(1);
    
    // Cook dinner
    cook_dinner(4);
    
    return 0;
}

void set_mood(int mood) {
    switch(mood) {
        case 1:
            printf("Setting the mood to romantic...\n");
            break;
        case 2:
            printf("Setting the mood to cozy...\n");
            break;
        case 3:
            printf("Setting the mood to intimate...\n");
            break;
        default:
            printf("Invalid mood setting.\n");
    }
}

void turn_on_lights(int brightness) {
    printf("Turning on the lights to %d%% brightness...\n", brightness);
}

void play_music(int genre) {
    switch(genre) {
        case 1:
            printf("Playing some soft jazz...\n");
            break;
        case 2:
            printf("Playing some classical music...\n");
            break;
        case 3:
            printf("Playing some romantic ballads...\n");
            break;
        default:
            printf("Invalid music genre.\n");
    }
}

void cook_dinner(int dish) {
    switch(dish) {
        case 1:
            printf("Cooking a delicious pasta dish...\n");
            break;
        case 2:
            printf("Grilling some juicy steaks...\n");
            break;
        case 3:
            printf("Preparing a fresh salad...\n");
            break;
        case 4:
            printf("Baking a decadent chocolate cake...\n");
            break;
        default:
            printf("Invalid dinner choice.\n");
    }
}