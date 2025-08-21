//MISTRAL-7B DATASET v1.0 Category: Traffic Light Controller ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3
#define RED 1
#define YELLOW 2
#define GREEN 3

int main()
{
    int traffic_light[ROWS][COLS]; // Traffic Light Intersection
    int i, j;

    // Initializing the traffic light with RED color
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            traffic_light[i][j] = RED;
        }
    }

    srand(time(NULL)); // Seeding the random number generator

    while (1) {
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                switch (traffic_light[i][j]) {
                    case RED:
                        traffic_light[i][j] = YELLOW;
                        printf("\033[%d;%dH%s", i + 1, j + 1, "YELLOW");
                        sleep(1);
                        traffic_light[i][j] = GREEN;
                        printf("\033[%d;%dH%s", i + 1, j + 1, "GREEN");
                        sleep(5);
                        traffic_light[i][j] = RED;
                        printf("\033[%d;%dH%s", i + 1, j + 1, "RED");
                        break;

                    case YELLOW:
                        traffic_light[i][j] = GREEN;
                        printf("\033[%d;%dH%s", i + 1, j + 1, "GREEN");
                        sleep(5);
                        traffic_light[i][j] = RED;
                        printf("\033[%d;%dH%s", i + 1, j + 1, "RED");
                        break;

                    case GREEN:
                        traffic_light[i][j] = RED;
                        printf("\033[%d;%dH%s", i + 1, j + 1, "RED");
                        sleep(5);
                        traffic_light[i][j] = YELLOW;
                        printf("\033[%d;%dH%s", i + 1, j + 1, "YELLOW");
                        sleep(1);
                        break;
                }
            }
        }
    }

    return 0;
}