//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: retro
// Behold, the Odyssey of a Retro C Program!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Embark on a pixelated quest!
typedef struct {
    int x, y;
    char glyph;
} Entity;

// Our grid, a mosaic of possibilities
Entity grid[25][80];

// Control the flow of time
clock_t frame_time;

// A tapestry of colors to adorn our world
const char *colors[] = {
    "WHITE", "RED", "GREEN", "YELLOW", "BLUE", "MAGENTA", "CYAN", "GRAY"
};

// A symphony of sounds to accompany our adventure
const char *sounds[] = {
    "BOING", "THUD", "PING", "CLANG", "HONK", "BANG", "SCREAM"
};

// Initialize our realm, setting the stage for adventure
void init_world() {
    frame_time = clock();

    // Populate our grid with an eclectic cast of characters
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 80; j++) {
            grid[i][j].x = j;
            grid[i][j].y = i;
            grid[i][j].glyph = ' ';
        }
    }

    // Sprinkle some random entities for visual delight
    srand(time(NULL));
    for (int i = 0; i < 100; i++) {
        int x = rand() % 80;
        int y = rand() % 25;
        grid[y][x].glyph = '@';
    }
}

// The heartbeat of our world, driving the passage of time
void update() {
    // Calculate time elapsed since last frame
    clock_t current_time = clock();
    float dt = (current_time - frame_time) / (float) CLOCKS_PER_SEC;
    frame_time = current_time;

    // Update the grid, letting our entities dance
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 80; j++) {
            Entity *entity = &grid[i][j];
            if (entity->glyph != ' ') {
                if (entity->x < 80 - 1) {
                    entity->x++;
                } else {
                    entity->x = 0;
                }
            }
        }
    }
}

// Render our world, giving it visual form
void draw() {
    // Clear the screen, a blank canvas for our creation
    printf("\033[2J");

    // Paint the grid, character by character
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 80; j++) {
            Entity *entity = &grid[i][j];
            if (entity->glyph != ' ') {
                // Add a touch of color to our character
                printf("\033[%dm%c", rand() % 8 + 30, entity->glyph);
            } else {
                // Empty space, the void between our characters
                printf(" ");
            }
        }
        // End of line, preparing for the next row
        printf("\n");
    }
}

// The grand finale, where it all comes together
int main() {
    // Initialize our world, the foundation of our adventure
    init_world();

    // A timeless loop, the eternal dance of our world
    while (1) {
        // Update our realm, driving the flow of time
        update();
        // Render the world, giving it visual form
        draw();
    }

    return 0;
}