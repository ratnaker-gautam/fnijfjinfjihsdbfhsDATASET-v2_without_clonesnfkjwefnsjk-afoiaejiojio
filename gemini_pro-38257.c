//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100

char ASCII_art[MAX_WIDTH][MAX_HEIGHT];
int width, height;

void print_ASCII_art() {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", ASCII_art[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // The great detective's text
    char text[] = "Elementary, my dear Watson.";
    
    // Calculate the dimensions of the ASCII art
    width = strlen(text);
    height = 5;
    
    // Initialize the ASCII art with spaces
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            ASCII_art[i][j] = ' ';
        }
    }
    
    // Draw the letters of the text in ASCII art
    
    // Letter "E"
    for (int i = 0; i < height; i++) {
        ASCII_art[i][0] = '*';
        ASCII_art[i][1] = '*';
    }
    for (int i = 0; i < width; i++) {
        ASCII_art[height/2][i] = '*';
    }
    
    // Letter "l"
    for (int i = 0; i < height; i++) {
        ASCII_art[i][width/2] = '*';
    }
    
    // Letter "e"
    for (int i = 0; i < height; i++) {
        ASCII_art[i][width-1] = '*';
        ASCII_art[i][width-2] = '*';
    }
    for (int i = 0; i < width; i++) {
        ASCII_art[height/2][i] = '*';
    }
    
    // Letter "m"
    for (int i = 0; i < height; i++) {
        ASCII_art[i][width-3] = '*';
    }
    for (int i = 0; i < width; i++) {
        ASCII_art[i][width/2] = '*';
        ASCII_art[i][width-1] = '*';
    }
    
    // Letter "e"
    for (int i = 0; i < height; i++) {
        ASCII_art[i][width-2] = '*';
        ASCII_art[i][width-3] = '*';
    }
    for (int i = 0; i < width; i++) {
        ASCII_art[height/2][i] = '*';
    }
    
    // Letter "n"
    for (int i = 0; i < height; i++) {
        ASCII_art[i][width-4] = '*';
    }
    for (int i = 0; i < width; i++) {
        ASCII_art[i][width/2] = '*';
    }
    
    // Letter "t"
    for (int i = 0; i < height; i++) {
        ASCII_art[i][width-5] = '*';
    }
    for (int i = 0; i < width; i++) {
        ASCII_art[height-1][i] = '*';
    }
    
    // Letter "a"
    for (int i = 0; i < height; i++) {
        ASCII_art[i][width-6] = '*';
        ASCII_art[i][width-7] = '*';
    }
    for (int i = 0; i < width; i++) {
        ASCII_art[height/2][i] = '*';
    }
    
    // Letter "r"
    for (int i = 0; i < height; i++) {
        ASCII_art[i][width-8] = '*';
        ASCII_art[i][width-9] = '*';
    }
    for (int i = 0; i < width; i++) {
        ASCII_art[height/2][i] = '*';
        ASCII_art[height-1][i] = '*';
    }
    
    // Letter "y"
    for (int i = 0; i < height; i++) {
        ASCII_art[i][width-10] = '*';
    }
    for (int i = 0; i < width; i++) {
        ASCII_art[i][width/2] = '*';
        ASCII_art[height-1][i] = '*';
    }
    
    // Print the ASCII art
    print_ASCII_art();
    
    return 0;
}