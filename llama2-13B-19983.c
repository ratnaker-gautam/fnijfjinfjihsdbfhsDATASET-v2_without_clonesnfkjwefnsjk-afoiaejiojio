//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WX_MAX 100
#define WY_MAX 100

// Global variables
int wx, wy, wspeedx, wspeedy, wrain, wthunder;

// Function declarations
void update_weather();
void draw_weather();
void handle_input();

int main() {
    // Initialize weather variables
    wx = WX_MAX/2;
    wy = WY_MAX/2;
    wspeedx = 1;
    wspeedy = 1;
    wrain = 0;
    wthunder = 0;

    // Main loop
    while (1) {
        update_weather();
        draw_weather();
        handle_input();
    }
    return 0;
}

// Update weather function
void update_weather() {
    // Update position
    wx += wspeedx;
    wy += wspeedy;

    // Check for boundaries
    if (wx <= 0 || wx >= WX_MAX || wy <= 0 || wy >= WY_MAX) {
        wspeedx = -wspeedx;
        wy = wy > 0 ? wy - 1 : wy + 1;
    }

    // Check for rain and thunder
    wrain = (rand() % 100) < 50;
    wthunder = (rand() % 100) < 50;
}

// Draw weather function
void draw_weather() {
    // Clear screen
    system("cls");

    // Draw clouds
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (i * 10 + j >= wx && i * 10 + j <= wx + 10 &&
                    j * 10 + i >= wy && j * 10 + i <= wy + 10) {
                printf("   ");
            } else {
                printf("  ");
            }
        }
    }

    // Draw rain drops
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (i * 10 + j >= wx && i * 10 + j <= wx + 10 &&
                    j * 10 + i >= wy && j * 10 + i <= wy + 10 && wrain) {
                printf("O");
            }
        }
    }

    // Draw lightning
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 10; j++) {
            if (i * 10 + j >= wx && i * 10 + j <= wx + 10 &&
                    j * 10 + i >= wy && j * 10 + i <= wy + 10 && wthunder) {
                printf("_");
            }
        }
    }

    // Draw wind arrow
    if (wspeedy != 0) {
        printf("{\\|/");
    }
}

// Handle input function
void handle_input() {
    // Check for key presses
    if (getch() == 27) {
        // Exit program
        return 0;
    }
}