//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_RAIN 1000
#define DRY '.'
#define RAIN '*'
#define LIGHTNING '!'

int main(void) {
    srand(time(NULL));
    char weather[HEIGHT][WIDTH];
    memset(weather, DRY, sizeof(weather));
    int rain = 0;
    int lightning = 0;

    while (1) {
        system("clear");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", weather[i][j]);
            }
            printf("\n");
        }
        usleep(166666);

        if (rain > 0) {
            rain--;
            for (int i = 0; i < HEIGHT; i++) {
                for (int j = 0; j < WIDTH; j++) {
                    if (weather[i][j] == RAIN) {
                        weather[i][j] = DRY;
                    }
                }
            }
        }

        if (lightning > 0) {
            lightning--;
            int x = rand() % WIDTH;
            int y = rand() % HEIGHT;
            weather[y][x] = LIGHTNING;
        }

        if (rain == 0 && lightning == 0) {
            int chance = rand() % 100;
            if (chance < 5) {
                rain = rand() % MAX_RAIN + 1;
            } else if (chance < 15) {
                lightning = 1;
            }
        }
    }
    return 0;
}