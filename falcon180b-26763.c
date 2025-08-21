//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

char weather[HEIGHT][WIDTH];

void init_weather() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather[i][j] = '.';
        }
    }
}

void print_weather() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", weather[i][j]);
        }
        printf("\n");
    }
}

void simulate_weather(int days) {
    srand(time(NULL));

    for (int i = 0; i < days; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            for (int k = 0; k < WIDTH; k++) {
                int neighbors = 0;

                if (j > 0 && weather[(j - 1)][k] == '*') {
                    neighbors++;
                }
                if (j < HEIGHT - 1 && weather[(j + 1)][k] == '*') {
                    neighbors++;
                }
                if (k > 0 && weather[j][k - 1] == '*') {
                    neighbors++;
                }
                if (k < WIDTH - 1 && weather[j][k + 1] == '*') {
                    neighbors++;
                }

                if (weather[j][k] == '*' && neighbors < 2) {
                    weather[j][k] = '.';
                } else if (weather[j][k] == '.' && neighbors == 3) {
                    weather[j][k] = '*';
                }
            }
        }
        print_weather();
        printf("Press any key to continue...\n");
        getchar();
    }
}

int main() {
    init_weather();
    simulate_weather(10);

    return 0;
}