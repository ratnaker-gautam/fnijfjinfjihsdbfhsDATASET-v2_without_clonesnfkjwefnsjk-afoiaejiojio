//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ANSI color codes
#define RESET   "\033[0m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define GREEN   "\033[1;32m"
#define RED     "\033[1;31m"

// Dimensions of the pixel art
#define HEIGHT  5
#define WIDTH   11

// Create a shocked face pixel art
void drawShockedFace() {
    char shockedFace[HEIGHT][WIDTH] = {
        {' ', ' ', 'O', ' ', 'O', ' ', ' ', ' ', ' ', ' ', ' ',},
        {' ', ' ', ' ', '_', ' ', ' ', ' ', ' ', ' ', ' ',},
        {' ', '/', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ',},
        {' ', '\\', '_', '_', '_', '_', '_', '_', '/', ' ', ' ',},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ',}, 
    };

    // Print the shocked face
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (shockedFace[i][j] == 'O') {
                printf(YELLOW "%c" RESET, shockedFace[i][j]); // eyes
            } else if (shockedFace[i][j] == '_') {
                printf(BLUE "%c" RESET, shockedFace[i][j]); // mouth
            } else if (shockedFace[i][j] == '/') {
                printf(GREEN "%c" RESET, shockedFace[i][j]); // mouth outline
            } else if (shockedFace[i][j] == '\\') {
                printf(GREEN "%c" RESET, shockedFace[i][j]); // mouth outline
            } else {
                printf("%c", shockedFace[i][j]); // normal characters
            }
        }
        printf("\n");
    }
}

// Function to generate a random "shocked" color in case of surprises!
void generateRandomShockedColor() {
    int randomColor = rand() % 7;
    switch(randomColor) {
        case 0: printf(RED "Surprise! Red is the color!" RESET "\n"); break;
        case 1: printf(GREEN "Oops! Green comes in!" RESET "\n"); break;
        case 2: printf(BLUE "Whoa! Blue surprises you!" RESET "\n"); break;
        case 3: printf(YELLOW "Oh no! It's Yellow!" RESET "\n"); break;
        case 4: printf("\033[1;35m Surprise! Purple strikes!\033[0m\n"); break;
        case 5: printf("\033[1;36m A shocking teal!\033[0m\n"); break;
        case 6: printf("\033[1;37m White surprises you!\033[0m\n"); break;
        default: printf("No color surprised!\n");
    }
}

int main() {
    printf("Welcome to the Shocked Pixel Art Generator!\n");
    printf("Generating a shocked face...\n\n");
    
    drawShockedFace();
    
    printf("\nLet's see what surprises await...\n");
    generateRandomShockedColor();
    
    return 0;
}