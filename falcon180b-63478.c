//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 80

// Function prototypes
void init_weather(char weather[HEIGHT][WIDTH]);
void print_weather(char weather[HEIGHT][WIDTH]);
void simulate_weather(char weather[HEIGHT][WIDTH]);

int main() {
    srand(time(NULL));
    char weather[HEIGHT][WIDTH];

    init_weather(weather);
    while (1) {
        system("clear");
        print_weather(weather);
        simulate_weather(weather);
        usleep(100000);
    }

    return 0;
}

void init_weather(char weather[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather[i][j] = '.';
        }
    }
}

void print_weather(char weather[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", weather[i][j]);
        }
        printf("\n");
    }
}

void simulate_weather(char weather[HEIGHT][WIDTH]) {
    int x, y;
    for (int i = 0; i < 5; i++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (weather[x][y] == '.') {
            weather[x][y] = '*';
        }
    }
}