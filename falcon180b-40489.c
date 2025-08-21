//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 30
#define RAINDROPS 100

void print_weather(int weather) {
    switch(weather) {
        case 0:
            printf("It's a sunny day!\n");
            break;
        case 1:
            printf("It's a cloudy day.\n");
            break;
        case 2:
            printf("It's raining.\n");
            break;
        default:
            printf("Invalid weather.\n");
    }
}

void print_map(int map[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if(map[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    int weather = 0;
    int map[HEIGHT][WIDTH] = {{0}};
    int raindrops[RAINDROPS][2] = {{0}};
    int num_raindrops = 0;
    int i, j, k;

    srand(time(NULL));

    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            map[i][j] = rand() % 2;
        }
    }

    while(1) {
        system("clear");
        print_map(map);
        print_weather(weather);

        for(k = 0; k < num_raindrops; k++) {
            i = raindrops[k][0];
            j = raindrops[k][1];

            if(i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH) {
                map[i][j] = 1;
            }

            if(i < 0 || i >= HEIGHT || j < 0 || j >= WIDTH) {
                raindrops[k][0] = -1;
                raindrops[k][1] = -1;
            } else {
                raindrops[k][0]++;
                raindrops[k][1]++;
            }
        }

        if(weather == 0 && (rand() % 100) < 50) {
            weather = 1;
        } else if(weather == 1 && (rand() % 100) < 30) {
            weather = 2;
        } else if(weather == 2 && (rand() % 100) < 20) {
            weather = 0;
        }

        if(weather == 2) {
            for(k = 0; k < num_raindrops; k++) {
                i = raindrops[k][0];
                j = raindrops[k][1];

                if(i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH) {
                    map[i][j] = 1;
                }

                if(i < 0 || i >= HEIGHT || j < 0 || j >= WIDTH) {
                    raindrops[k][0] = -1;
                    raindrops[k][1] = -1;
                } else {
                    raindrops[k][0]++;
                    raindrops[k][1]++;
                }
            }
        }

        printf("\nPress enter to continue...\n");
        getchar();
    }

    return 0;
}