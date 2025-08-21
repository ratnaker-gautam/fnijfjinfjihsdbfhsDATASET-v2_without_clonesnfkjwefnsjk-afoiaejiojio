//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define MAX_TEMP 100
#define MIN_TEMP -100
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0

typedef struct {
    int temperature;
    int humidity;
} Weather;

Weather weather[SIZE];

void init() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        weather[i].temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        weather[i].humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    }
}

void print_weather(int index) {
    printf("Temperature: %d\n", weather[index].temperature);
    printf("Humidity: %d\n", weather[index].humidity);
}

int main() {
    init();
    int choice;
    while (1) {
        printf("Weather Simulation\n");
        printf("1. Print Weather\n");
        printf("2. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter index (0-99): ");
                scanf("%d", &choice);
                if (choice >= 0 && choice < SIZE) {
                    print_weather(choice);
                } else {
                    printf("Invalid index.\n");
                }
                break;
            case 2:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}