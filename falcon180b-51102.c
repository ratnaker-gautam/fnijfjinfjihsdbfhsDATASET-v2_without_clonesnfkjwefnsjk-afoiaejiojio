//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100

typedef struct {
    char name[20];
    int temperature;
    int humidity;
} City;

void generate_random_city(City* city) {
    city->temperature = rand() % 100;
    city->humidity = rand() % 100;
    sprintf(city->name, "City %d", rand() % MAX_CITIES);
}

void print_city(City* city) {
    printf("Name: %s\n", city->name);
    printf("Temperature: %d\n", city->temperature);
    printf("Humidity: %d\n\n", city->humidity);
}

int main() {
    srand(time(NULL));

    City cities[MAX_CITIES];

    for (int i = 0; i < MAX_CITIES; i++) {
        generate_random_city(&cities[i]);
    }

    int user_choice;
    do {
        printf("Weather Simulation\n");
        printf("1. Print city information\n");
        printf("2. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &user_choice);

        switch (user_choice) {
            case 1:
                for (int i = 0; i < MAX_CITIES; i++) {
                    print_city(&cities[i]);
                }
                break;
            case 2:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (user_choice!= 2);

    return 0;
}