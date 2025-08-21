//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10

// Characters that represent pixels
const char *EMPTY_PIXEL = " ";
const char *FILLED_PIXEL = "■";

// Function to clear the console
void clear_console() {
    // Here we use ANSI escape codes to clear the screen
    printf("\033[H\033[J");
}

// Function to create a pixel art frame
void create_frame(char canvas[HEIGHT][WIDTH]) {
    // Include margins
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

// Function to draw a smiley face in the canvas
void draw_smiley(char canvas[HEIGHT][WIDTH]) {
    canvas[2][5] = '*'; // Left eye
    canvas[2][14] = '*'; // Right eye
    canvas[5][7] = '_'; // Mouth one part
    canvas[5][8] = '_'; // Mouth second part
    canvas[4][6] = '<'; // Mouth left side
    canvas[4][9] = '>'; // Mouth right side

    // The round parts of the smiley (sad attempt at curves)
    for (int i = 3; i < 5; i++) {
        canvas[i][6] = FILLED_PIXEL[0];
        canvas[i][9] = FILLED_PIXEL[0];
    }
}

// Function to print the canvas
void print_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (canvas[i][j] == ' ') {
                printf("%s", EMPTY_PIXEL);
            } else {
                printf("%s", FILLED_PIXEL);
            }
        }
        printf("\n");
    }
}

// Function to update pixel art every half second in a funny loop
void update_art(int total_frames) {
    for (int frame = 0; frame < total_frames; frame++) {
        char canvas[HEIGHT][WIDTH];
        create_frame(canvas);
        clear_console();

        // Draw a fresh smiley in each frame
        draw_smiley(canvas);

        // Print the canvas
        print_canvas(canvas);
        
        // Adding riveting delay for not making it too quick!
        usleep(500000); // Half a second delay for dramatic effect
    }
}

int main() {
    printf("Welcome to the most riveting Pixel Art Generator!\n");
    printf("Prepare your eyeballs for the stunning, scintillating, and somewhat bewildering art display!\n\n");
    
    // Let's generate a smiley face for 10 frames
    update_art(10);
    
    printf("I hope you enjoyed my pixel masterpiece! It was built with love and a tiny bit of madness.\n");
    printf("Press any key to exit...\n");
    getchar(); // Wait for user input before closing (no fancy windows here!)

    return 0;
}