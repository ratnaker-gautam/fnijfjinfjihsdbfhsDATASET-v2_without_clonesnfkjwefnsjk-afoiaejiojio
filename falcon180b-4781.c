//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 10
#define MAX_DAYS 365
#define MIN_TEMP -20
#define MAX_TEMP 50

struct City {
    char name[20];
    int temperature[MAX_DAYS];
};

struct City cities[MAX_CITIES];
int num_cities = 0;

void add_city(char *name) {
    if (num_cities >= MAX_CITIES) {
        printf("Error: Maximum number of cities reached.\n");
        return;
    }

    strcpy(cities[num_cities].name, name);
    for (int i = 0; i < MAX_DAYS; i++) {
        cities[num_cities].temperature[i] = rand() % (MAX_TEMP - MIN_TEMP) + MIN_TEMP;
    }

    num_cities++;
}

void print_city(int city_index) {
    printf("City: %s\n", cities[city_index].name);

    for (int i = 0; i < MAX_DAYS; i++) {
        printf("%3d ", cities[city_index].temperature[i]);
    }

    printf("\n");
}

int main() {
    srand(time(NULL));

    int choice;
    do {
        printf("Weather Simulation\n");
        printf("1. Add city\n");
        printf("2. Print city\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char name[20];
                printf("Enter city name: ");
                scanf("%s", name);
                add_city(name);
                break;
            case 2:
                printf("Enter city index: ");
                scanf("%d", &choice);
                print_city(choice - 1);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 3);

    return 0;
}