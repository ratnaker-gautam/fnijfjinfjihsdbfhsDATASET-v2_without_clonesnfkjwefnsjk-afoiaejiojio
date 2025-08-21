//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define NUM_CITIES 5
#define WIDTH 30
#define HEIGHT 10

typedef struct {
    int x, y;
} City;

typedef struct {
    int temp;
    int humidity;
} Weather;

City cities[NUM_CITIES];
Weather weather[SIZE][SIZE];

void init_cities() {
    int i;
    for (i = 0; i < NUM_CITIES; i++) {
        cities[i].x = rand() % (WIDTH / 2) + WIDTH / 4;
        cities[i].y = rand() % (HEIGHT / 2) + HEIGHT / 4;
    }
}

void init_weather() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            weather[i][j].temp = rand() % 50 + 5;
            weather[i][j].humidity = rand() % 100;
        }
    }
}

void print_weather() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("(%d, %d) T: %d H: %d ", j, i, weather[i][j].temp, weather[i][j].humidity);
        }
        printf("\n");
    }
}

void simulate_weather() {
    int i, j, temp_change, humidity_change;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            temp_change = 0;
            humidity_change = 0;

            for (int k = 0; k < NUM_CITIES; k++) {
                if (j == cities[k].y && i == cities[k].x) {
                    temp_change += rand() % 5 - 2;
                    humidity_change += rand() % 10;
                }
            }

            weather[i][j].temp += temp_change;
            weather[i][j].humidity += humidity_change;
        }
    }
}

int main() {
    srand(time(NULL));

    init_cities();
    init_weather();

    for (int i = 0; i < 10; i++) {
        simulate_weather();
        print_weather();
        sleep(1);
        system("clear"); // or use other method to clear the terminal
    }

    return 0;
}