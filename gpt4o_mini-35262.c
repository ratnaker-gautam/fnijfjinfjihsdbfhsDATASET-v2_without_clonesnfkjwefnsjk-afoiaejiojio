//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

void clearScreen() {
    printf("\033[H\033[J"); // Clear the terminal screen
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (canvas[i][j] == ' ') {
                printf("  "); // Empty pixel
            } else {
                printf("\033[48;5;%dm  \033[0m", canvas[i][j]); // Print colored pixel
            }
        }
        printf("\n");
    }
}

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' '; // Start with an empty canvas
        }
    }
}

void userInput(char canvas[HEIGHT][WIDTH]) {
    int x, y, color;
    char command[100];

    printf("Enter 'x y color' to color a pixel (0-255), 'exit' to finish:\n");

    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        
        if (strcmp(command, "exit\n") == 0) {
            break; // Exit the loop if the user types 'exit'
        }

        if (sscanf(command, "%d %d %d", &x, &y, &color) == 3) {
            if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && color >= 0 && color <= 255) {
                canvas[y][x] = color; // Set the color of the specified pixel
            } else {
                printf("Invalid input. Please enter valid coordinates and color.\n");
            }
        } else {
            printf("Invalid format. Please enter in the format 'x y color'.\n");
        }
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];
    initializeCanvas(canvas);

    printf("Welcome to the Pixel Art Generator!\n");
    printf("You can color pixels by specifying their coordinates (x, y) and color value (0-255).\n");
    
    while (1) {
        clearScreen();
        printCanvas(canvas);
        
        userInput(canvas);
        clearScreen();
        printCanvas(canvas);
        printf("Art is done! Type 'exit' to finish or continue coloring.\n\n");
    }

    printf("Thank you for using the Pixel Art Generator! Have a colorful day!\n");
    return 0;
}