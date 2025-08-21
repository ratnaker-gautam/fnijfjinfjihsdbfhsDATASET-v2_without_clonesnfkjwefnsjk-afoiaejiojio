//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: artistic
// Home Sweet Home
// A symphony of light, orchestrated by code
// Written in the canvas of C, with brushstrokes of creativity

#include <stdio.h>
#include <stdlib.h>

// Our palette of light
enum LightColors {
    SUNSET_RED,
    CELESTIAL_BLUE,
    EMERALD_GREEN,
    AMBER_YELLOW
};

// The canvas where our light dances
struct Room {
    enum LightColors lightColor;
    int intensity;
};

// The conductor of our lighting symphony
void adjustLight(struct Room* room, enum LightColors color, int intensity) {
    room->lightColor = color;
    room->intensity = intensity;
}

// Let the light paint our canvas
void displayRoom(struct Room* room) {
    // Brushstrokes of light
    printf("Light color: ");
    switch (room->lightColor) {
        case SUNSET_RED: printf("Sunset red\n"); break;
        case CELESTIAL_BLUE: printf("Celestial blue\n"); break;
        case EMERALD_GREEN: printf("Emerald green\n"); break;
        case AMBER_YELLOW: printf("Amber yellow\n"); break;
    }

    printf("Intensity: %d\n", room->intensity);
}

// The conductor's symphony
int main() {
    // Our living room, a canvas of warmth and comfort
    struct Room livingRoom;

    // Dawn breaks, painting the room in golden hues
    adjustLight(&livingRoom, SUNSET_RED, 50);
    displayRoom(&livingRoom);

    // Day unfolds, illuminating the room with celestial blue
    adjustLight(&livingRoom, CELESTIAL_BLUE, 100);
    displayRoom(&livingRoom);

    // Evening whispers, casting emerald shadows
    adjustLight(&livingRoom, EMERALD_GREEN, 75);
    displayRoom(&livingRoom);

    // Night descends, enveloping the room in amber warmth
    adjustLight(&livingRoom, AMBER_YELLOW, 25);
    displayRoom(&livingRoom);

    return 0;
}