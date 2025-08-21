//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct spaceman {
    int x, y;
    char *name;
};

struct planet {
    int x, y;
    int radius;
    char *name;
};

int main() {
    srand(time(NULL));

    // Create the spaceman
    struct spaceman spaceman = {0, 0, "Neo"};

    // Create a list of planets
    struct planet planets[] = {
        {100, 100, 50, "Earth"},
        {200, 200, 100, "Jupiter"},
        {300, 300, 150, "Uranus"},
        {400, 400, 200, "Neptune"}
    };

    // The main game loop
    while (1) {
        // Clear the screen
        printf("\033[2J\033[H");

        // Draw the planets
        for (int i = 0; i < 4; i++) {
            struct planet planet = planets[i];
            printf("\033[%d;%dH%s", planet.y, planet.x, planet.name);
        }

        // Draw the spaceman
        printf("\033[%d;%dH%s", spaceman.y, spaceman.x, spaceman.name);

        // Get the user's input
        char input = getchar();

        // Move the spaceman
        switch (input) {
            case 'w':
                spaceman.y--;
                break;
            case 'a':
                spaceman.x--;
                break;
            case 's':
                spaceman.y++;
                break;
            case 'd':
                spaceman.x++;
                break;
        }

        // Check for collisions between the spaceman and the planets
        for (int i = 0; i < 4; i++) {
            struct planet planet = planets[i];
            int dx = spaceman.x - planet.x;
            int dy = spaceman.y - planet.y;
            int distance = dx * dx + dy * dy;
            if (distance < planet.radius * planet.radius) {
                printf("You have landed on %s!\n", planet.name);
                exit(0);
            }
        }
    }

    return 0;
}