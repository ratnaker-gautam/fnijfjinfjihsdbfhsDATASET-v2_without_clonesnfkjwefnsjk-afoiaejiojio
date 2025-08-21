//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: relaxed
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define SIZE 20

typedef struct {
    int x;
    int y;
} Cell;

Cell weather[SIZE][SIZE];

void init_weather() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            weather[i][j].x = rand() % 3;
            weather[i][j].y = rand() % 3;
        }
    }
}

void print_weather() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", weather[i][j].x);
        }
        printf("\n");
    }
}

void update_weather() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int sum = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    sum += weather[(i+k)%SIZE][(j+l)%SIZE].x;
                }
            }
            weather[i][j].x = (sum > 7)? 0 : (sum < 4)? 1 : 2;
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