//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 32
#define HEIGHT 16

// Function prototypes
void clearScreen();
void drawPixelArt(char art[HEIGHT][WIDTH]);
void updateArt(char art[HEIGHT][WIDTH], int frame);
void getInput();

// Main function
int main() {
    char pixelArt[HEIGHT][WIDTH] = {0};
    int frame = 0;
    
    // Initialize pixel art with a simple pattern
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            pixelArt[i][j] = ' ';
        }
    }
    
    // Main loop
    while (1) {
        clearScreen();
        updateArt(pixelArt, frame);
        drawPixelArt(pixelArt);
        frame++;
        usleep(200000);  // Sleep for 200ms
        getInput();      // Check for user input
    }
    
    return 0;
}

// Function to clear the terminal screen
void clearScreen() {
    printf("\033[H\033[J");
}

// Function to draw pixel art on the terminal
void drawPixelArt(char art[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(art[i][j]);
        }
        putchar('\n');
    }
}

// Function to update the pixel art based on the frame
void updateArt(char art[HEIGHT][WIDTH], int frame) {
    // Clear the art array for a new frame
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            art[i][j] = ' ';
        }
    }

    // Create a simple animated pattern (a moving square)
    int squareSize = 3;
    int xStart = (frame % (WIDTH - squareSize));
    int yStart = HEIGHT / 2 - squareSize / 2;
    
    // Fill in the square
    for (int i = 0; i < squareSize; i++) {
        for (int j = 0; j < squareSize; j++) {
            art[yStart + i][xStart + j] = '#';
        }
    }
}

// Check for user input
void getInput() {
    struct termios oldt, newt;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    
    if (kbhit()) {
        char c = getchar();
        if (c == 'q') {
            clearScreen();
            printf("Exiting...\n");
            exit(0);
        }
    }
    
    tcsetattr(0, TCSANOW, &oldt);
}

// Function to detect if a key is hit (non-blocking)
int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int feedback;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    feedback = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if (feedback == 1) {
        return 1;  // Key hit detected
    }
    
    return 0;  // No key hit
}