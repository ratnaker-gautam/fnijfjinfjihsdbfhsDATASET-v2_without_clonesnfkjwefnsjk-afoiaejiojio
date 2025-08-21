//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITY 5
#define MAX_DAY 30
#define MIN_TEMP -10
#define MAX_TEMP 50

struct City {
    char name[20];
    int temp[MAX_DAY];
};

struct City city[MAX_CITY];

void init_cities() {
    for (int i = 0; i < MAX_CITY; i++) {
        sprintf(city[i].name, "City %d", i+1);
        for (int j = 0; j < MAX_DAY; j++) {
            city[i].temp[j] = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        }
    }
}

void print_cities() {
    for (int i = 0; i < MAX_CITY; i++) {
        printf("City %d:\n", i+1);
        for (int j = 0; j < MAX_DAY; j++) {
            printf("Day %d: %d\n", j+1, city[i].temp[j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_cities();

    int choice;
    while (1) {
        printf("1. Print weather\n2. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                print_cities();
                break;
            case 2:
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}