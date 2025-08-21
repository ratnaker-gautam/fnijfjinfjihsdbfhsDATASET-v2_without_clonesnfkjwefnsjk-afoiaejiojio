//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_TEMPS 100

struct city {
    char name[20];
    int x;
    int y;
    int temp;
};

void generate_cities(struct city* cities) {
    for (int i = 0; i < MAX_CITIES; i++) {
        cities[i].name[0] = '\0';
        cities[i].x = rand() % 100;
        cities[i].y = rand() % 100;
        cities[i].temp = rand() % 50 + 10;
    }
}

void print_cities(struct city* cities) {
    for (int i = 0; i < MAX_CITIES; i++) {
        printf("%s: %d degrees\n", cities[i].name, cities[i].temp);
    }
}

void simulate_weather(struct city* cities, int num_cities, int num_temps) {
    for (int i = 0; i < num_temps; i++) {
        for (int j = 0; j < num_cities; j++) {
            cities[j].temp += rand() % 10 - 5;
            if (cities[j].temp < 0) {
                cities[j].temp = 0;
            } else if (cities[j].temp > 50) {
                cities[j].temp = 50;
            }
        }
        printf("Weather simulation %d complete.\n", i + 1);
    }
}

int main() {
    srand(time(NULL));
    struct city cities[MAX_CITIES];
    generate_cities(cities);
    print_cities(cities);
    simulate_weather(cities, 10, 5);
    return 0;
}