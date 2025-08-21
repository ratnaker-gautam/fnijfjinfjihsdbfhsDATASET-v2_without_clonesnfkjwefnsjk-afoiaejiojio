//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 8
#define HEIGHT 8

// Function to display the pixel art
void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", canvas[i][j]);
        }
        printf("\n");
    }
}

// Function to fill canvas with a random character (pixel)
void fillRandomPixels(char canvas[HEIGHT][WIDTH]) {
    char pixels[] = {' ', '*', '#', '+', '.', '@', '%', '&'};
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int randomIndex = rand() % (sizeof(pixels) / sizeof(pixels[0]));
            canvas[i][j] = pixels[randomIndex];
        }
    }
}

// Function to clear the canvas
void clearCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' '; // empty pixel
        }
    }
}

// Function to draw a rectangle in the canvas 
void drawRectangle(char canvas[HEIGHT][WIDTH], int startX, int startY, int width, int height, char pixel) {
    for (int i = startY; i < startY + height && i < HEIGHT; i++) {
        for (int j = startX; j < startX + width && j < WIDTH; j++) {
            canvas[i][j] = pixel;
        }
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    char canvas[HEIGHT][WIDTH];
    clearCanvas(canvas);

    printf("Welcome to the Pixel Art Generator!\n");
    printf("Choose an option:\n1. Fill with random pixels\n2. Draw a rectangle\n3. Clear the canvas\n4. Exit\n");

    int choice = 0;
    while (choice != 4) {
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                fillRandomPixels(canvas);
                displayCanvas(canvas);
                break;
            case 2:
                printf("Enter the starting (x, y) coordinates for rectangle: ");
                int startX, startY;
                scanf("%d %d", &startX, &startY);

                printf("Enter the width and height of rectangle: ");
                int rectWidth, rectHeight;
                scanf("%d %d", &rectWidth, &rectHeight);

                printf("Enter a character for the rectangle: ");
                char pixel;
                scanf(" %c", &pixel);

                drawRectangle(canvas, startX, startY, rectWidth, rectHeight, pixel);
                displayCanvas(canvas);
                break;
            case 3:
                clearCanvas(canvas);
                printf("Canvas cleared!\n");
                break;
            case 4:
                printf("Exiting. Thank you for using the Pixel Art Generator!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}