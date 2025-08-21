//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: relaxed
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAX_CITY 100

typedef struct city {
    char name[20];
    int temperature;
    int humidity;
    int pressure;
} City;

City cities[MAX_CITY];

void initCity(City *city) {
    city->temperature = rand() % 50 + 1;
    city->humidity = rand() % 101;
    city->pressure = rand() % 101;
}

void printCity(City *city) {
    printf("City: %s\n", city->name);
    printf("Temperature: %d\n", city->temperature);
    printf("Humidity: %d\n", city->humidity);
    printf("Pressure: %d\n", city->pressure);
    printf("\n");
}

int main() {
    srand(time(NULL));
    int i;
    for(i = 0; i < MAX_CITY; i++) {
        sprintf(cities[i].name, "City %d", i+1);
        initCity(&cities[i]);
    }
    int choice;
    while(1) {
        printf("1. Print Weather\n");
        printf("2. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                printf("Enter the city number: ");
                scanf("%d", &i);
                if(i >= 0 && i < MAX_CITY) {
                    printCity(&cities[i]);
                } else {
                    printf("Invalid city number.\n");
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