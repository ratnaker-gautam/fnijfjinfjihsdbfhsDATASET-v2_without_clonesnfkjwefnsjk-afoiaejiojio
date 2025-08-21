//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define TEMP_MIN -50
#define TEMP_MAX 50

// Struct to hold temperature values
typedef struct {
    int x;
    int y;
    int temp;
} Temp;

// Function to initialize weather simulation
void initWeather(Temp* weather) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather[i * WIDTH + j].x = i;
            weather[i * WIDTH + j].y = j;
            weather[i * WIDTH + j].temp = rand() % (TEMP_MAX - TEMP_MIN + 1) + TEMP_MIN;
        }
    }
}

// Function to print weather simulation
void printWeather(Temp* weather) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", weather[i * WIDTH + j].temp);
        }
        printf("\n");
    }
}

// Function to animate weather simulation
void animateWeather(Temp* weather) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int count = 0;
            int sum = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((k == 0 && l == 0) || (i + k < 0 || i + k >= HEIGHT || j + l < 0 || j + l >= WIDTH)) {
                        continue;
                    }
                    sum += weather[i + k * HEIGHT + j + l].temp;
                    count++;
                }
            }
            weather[i * WIDTH + j].temp = sum / count;
        }
    }
}

// Main function
int main() {
    srand(time(NULL));
    Temp weather[HEIGHT * WIDTH];
    initWeather(weather);
    while (1) {
        system("clear");
        printWeather(weather);
        animateWeather(weather);
        usleep(100000);
    }
    return 0;
}