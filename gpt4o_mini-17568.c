//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define CYAN "\033[96m"
#define MAGENTA "\033[95m"
#define YELLOW "\033[93m"
#define RESET "\033[0m"

void clearScreen() {
    // Clear terminal screen
    printf("\033[H\033[J");
}

void setCursorPosition(int x, int y) {
    // Move the cursor to position (x, y)
    printf("\033[%d;%dH", y, x);
}

void printPattern() {
    srand(time(NULL));
    char symbols[] = {'@', '#', '*', '&', '%', '$', '!', '^', '~'};
    
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            int index = rand() % (sizeof(symbols) / sizeof(symbols[0]));
            char symbol = symbols[index];

            // Randomly set color for each symbol
            switch(rand() % 3) {
                case 0: printf(CYAN "%c" RESET, symbol); break;
                case 1: printf(MAGENTA "%c" RESET, symbol); break;
                case 2: printf(YELLOW "%c" RESET, symbol); break;
            }
        }
        printf("\n");
    }
}

void delay(int seconds) {
    // Simple delay function
    sleep(seconds);
}

void printNeonLine(int length) {
    for (int i = 0; i < length; i++) {
        printf("%s %c", CYAN, ' ');
        printf(MAGENTA "%c" RESET, '-');
        printf(" ");
    }
}

int main() {
    clearScreen();
    
    // Print top neon line
    printNeonLine(WIDTH / 2);
    
    // Pattern loop
    for (int i = 0; i < 5; ++i) {
        // Print the cyberpunk pattern
        setCursorPosition(0, 0);
        printPattern();
        
        // Add a delay and clear the screen before next iteration
        delay(3);
        clearScreen();
    }
    
    // Print bottom neon line
    printNeonLine(WIDTH / 2);
    setCursorPosition(0, HEIGHT);
    printf(MAGENTA "Thank you for visiting the Neon City!" RESET);
    
    return 0;
}