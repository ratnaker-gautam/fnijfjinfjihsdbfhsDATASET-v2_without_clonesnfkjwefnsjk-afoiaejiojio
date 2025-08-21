//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 50
#define WIDTH 100
#define DROPS 500
#define SPEED 2

int main() {
    int i, j, k, n, m, count = 0;
    int weather[HEIGHT][WIDTH];

    srand(time(0));

    for(i = 0; i < HEIGHT; i++) {
        for(j = 0; j < WIDTH; j++) {
            weather[i][j] = rand() % 2;
        }
    }

    while(1) {
        system("clear");

        for(i = 0; i < HEIGHT; i++) {
            for(j = 0; j < WIDTH; j++) {
                if(weather[i][j] == 1) {
                    printf("\033[1;31m*\033[0m");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        if(count == DROPS) {
            count = 0;

            for(i = 0; i < HEIGHT; i++) {
                for(j = 0; j < WIDTH; j++) {
                    if(weather[i][j] == 1) {
                        n = rand() % 3;

                        if(n == 0) {
                            weather[i][j] = 0;
                        } else if(n == 1) {
                            weather[i][j] = 1;
                        } else {
                            weather[i][j] = 2;
                        }
                    } else if(weather[i][j] == 2) {
                        m = rand() % 2;

                        if(m == 0) {
                            weather[i][j] = 1;
                        } else {
                            weather[i][j] = 0;
                        }
                    }
                }
            }
        } else {
            count++;
        }

        usleep(100000);
    }

    return 0;
}