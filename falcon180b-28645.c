//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40

int main() {
    int weather[HEIGHT][WIDTH];
    int temp[HEIGHT][WIDTH];
    int humidity[HEIGHT][WIDTH];
    int pressure[HEIGHT][WIDTH];
    int wind[HEIGHT][WIDTH];
    int i, j;

    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            weather[i][j] = rand() % 7;
            temp[i][j] = rand() % 31 + 20;
            humidity[i][j] = rand() % 101;
            pressure[i][j] = rand() % 101;
            wind[i][j] = rand() % 31;
        }
    }

    printf("Weather Simulation\n");

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            switch (weather[i][j]) {
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf("☀");
                    break;
                case 2:
                    printf("☁");
                    break;
                case 3:
                    printf("☂");
                    break;
                case 4:
                    printf("❄");
                    break;
                case 5:
                    printf("⛈");
                    break;
                case 6:
                    printf("⚡");
                    break;
            }
        }
        printf("\n");
    }

    return 0;
}