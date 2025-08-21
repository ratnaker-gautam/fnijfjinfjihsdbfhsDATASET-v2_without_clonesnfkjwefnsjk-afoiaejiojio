//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: excited
// Behold, the ASCII Art Extravaganza! Let's paint a masterpiece of characters!

#include <stdio.h>
#include <stdlib.h>

// Declare a palette of characters to bring our art to life!
char palette[] = " .,-:;+*#%@";

// Define the canvas size, where our artistic dreams will unfold!
#define WIDTH 100
#define HEIGHT 50

// Create our masterpiece, a blank canvas awaiting transformation!
char canvas[HEIGHT][WIDTH];

// Random number generator, the magic wand that stirs the chaos!
int rand_int(int min, int max) { return rand() % (max - min) + min; }

// Scatter stars across the canvas, twinkling like celestial gems!
void sprinkle_stars(int n) {
    // Seed the random number generator for a touch of unpredictability!
    srand(time(NULL));

    // Cast n stars into the cosmic void, each a tiny spark of light!
    for (int i = 0; i < n; i++) {
        int x = rand_int(0, WIDTH);
        int y = rand_int(0, HEIGHT);
        canvas[y][x] = palette[rand_int(0, strlen(palette))];
    }
}

// Paint horizontal lines, like the threads of a cosmic tapestry!
void draw_horizontal_lines(int n) {
    // Determine the spacing between lines for a harmonious layout!
    int spacing = HEIGHT / n;

    // Weave n lines across the canvas, each a stroke of artistic brilliance!
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Embellish the canvas with characters from our palette, adding texture and depth!
            canvas[i * spacing][j] = palette[rand_int(0, strlen(palette))];
        }
    }
}

// Draw vertical lines, like the warp of a galactic loom!
void draw_vertical_lines(int n) {
    // Calculate the spacing between lines for a balanced composition!
    int spacing = WIDTH / n;

    // Erect n vertical lines, each a pillar of creativity!
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Adorn the canvas with characters from our palette, creating a vibrant and dynamic display!
            canvas[j][i * spacing] = palette[rand_int(0, strlen(palette))];
        }
    }
}

// Compose a mesmerizing pattern, where chaos and order dance together!
void create_pattern() {
    // Speckle the canvas with stars, sparkling like celestial dust!
    sprinkle_stars(100);

    // Paint horizontal lines, like the threads of a cosmic tapestry!
    draw_horizontal_lines(10);

    // Construct vertical lines, like the warp of a galactic loom!
    draw_vertical_lines(10);
}

// Display the masterpiece on the screen, a symphony of characters!
void display_canvas() {
    // Traverse the canvas, unveiling its hidden beauty!
    for (int i = 0; i < HEIGHT; i++) {
        // Print each row of characters, stitch by stitch!
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the canvas with a touch of artistic flair!
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }

    // Invoke the creative process, transforming the canvas into a masterpiece!
    create_pattern();

    // Unveil the ASCII Art Extravaganza, a testament to the power of imagination!
    display_canvas();

    return 0;
}