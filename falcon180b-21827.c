//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 30
#define DROPS 500
#define TEMP_MIN 10
#define TEMP_MAX 40
#define HUMIDITY_MIN 20
#define HUMIDITY_MAX 90

struct Cell {
    int temperature;
    int humidity;
};

void init_weather(struct Cell weather[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            weather[i][j].temperature = rand() % (TEMP_MAX - TEMP_MIN + 1) + TEMP_MIN;
            weather[i][j].humidity = rand() % (HUMIDITY_MAX - HUMIDITY_MIN + 1) + HUMIDITY_MIN;
        }
    }
}

void print_weather(struct Cell weather[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%.2d ", weather[i][j].temperature);
        }
        printf("\n");
    }
}

void simulate_weather(struct Cell weather[HEIGHT][WIDTH], int drops) {
    int i, j, k;
    for (k = 0; k < drops; k++) {
        i = rand() % HEIGHT;
        j = rand() % WIDTH;
        weather[i][j].temperature += rand() % 6 - 3;
        weather[i][j].humidity += rand() % 6 - 3;
    }
}

void main() {
    struct Cell weather[HEIGHT][WIDTH];
    srand(time(NULL));
    init_weather(weather);
    print_weather(weather);

    int choice;
    do {
        printf("\nEnter your choice:\n1. Simulate weather\n2. Print weather\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the number of drops: ");
                int drops;
                scanf("%d", &drops);
                simulate_weather(weather, drops);
                break;
            case 2:
                print_weather(weather);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    } while (1);
}