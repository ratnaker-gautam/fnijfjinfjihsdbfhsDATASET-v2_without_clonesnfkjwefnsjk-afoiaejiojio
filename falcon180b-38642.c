//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define RAIN 1
#define SUN 2
#define CLOUD 3

int weather[SIZE][SIZE];
int current_weather[SIZE][SIZE];

void init_weather() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            weather[i][j] = SUN;
        }
    }
}

void print_weather() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            switch (weather[i][j]) {
                case SUN:
                    printf(".");
                    break;
                case RAIN:
                    printf(" *");
                    break;
                case CLOUD:
                    printf(" @");
                    break;
            }
        }
        printf("\n");
    }
}

void update_weather() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int count = 0;
            if (i > 0 && weather[i-1][j] == RAIN)
                count++;
            if (i < SIZE-1 && weather[i+1][j] == RAIN)
                count++;
            if (j > 0 && weather[i][j-1] == RAIN)
                count++;
            if (j < SIZE-1 && weather[i][j+1] == RAIN)
                count++;
            if (count == 0) {
                current_weather[i][j] = SUN;
            } else if (count == 1) {
                current_weather[i][j] = CLOUD;
            } else {
                current_weather[i][j] = RAIN;
            }
        }
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            weather[i][j] = current_weather[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    init_weather();
    while (1) {
        system("clear");
        print_weather();
        update_weather();
        usleep(100000);
    }
    return 0;
}