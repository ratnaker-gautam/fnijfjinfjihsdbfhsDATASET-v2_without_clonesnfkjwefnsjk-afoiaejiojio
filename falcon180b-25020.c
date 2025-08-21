//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 80

// Function to draw weather
void draw_weather(char weather[HEIGHT][WIDTH]) {
    printf("\n\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", weather[i][j]);
        }
        printf("\n");
    }
}

// Function to generate random weather
void generate_weather(char weather[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather[i][j] = rand() % 3;
        }
    }
}

// Main function
int main() {
    srand(time(NULL));
    char weather[HEIGHT][WIDTH];

    // Initialize weather with clouds
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather[i][j] = 2;
        }
    }

    // Simulate weather changes
    int duration = 5;
    while (duration--) {
        generate_weather(weather);
        draw_weather(weather);
        printf("Press enter to continue...\n");
        getchar();
    }

    return 0;
}