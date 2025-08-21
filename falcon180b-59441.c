//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_CITIES 100
#define NUM_YEARS 100

struct city {
    char name[50];
    int population;
    int defense;
};

void init_cities(struct city* cities) {
    for (int i = 0; i < NUM_CITIES; i++) {
        cities[i].population = rand() % 100000 + 1;
        cities[i].defense = rand() % 1000 + 1;
        sprintf(cities[i].name, "City %d", i + 1);
    }
}

void print_city(const struct city* city) {
    printf("Name: %s\n", city->name);
    printf("Population: %d\n", city->population);
    printf("Defense: %d\n", city->defense);
    printf("\n");
}

void simulate_invasion(struct city* cities, int num_aliens, int num_years) {
    int num_invaded_cities = 0;
    for (int i = 0; i < num_years; i++) {
        for (int j = 0; j < num_aliens; j++) {
            int city_index = rand() % NUM_CITIES;
            if (cities[city_index].defense < cities[city_index].population * 10) {
                printf("City %s has been invaded by the aliens!\n", cities[city_index].name);
                num_invaded_cities++;
            }
        }
    }
    printf("The aliens have invaded %d cities out of %d.\n", num_invaded_cities, NUM_CITIES);
}

int main() {
    srand(time(NULL));
    struct city cities[NUM_CITIES];
    init_cities(cities);
    int num_aliens, num_years;
    printf("Enter the number of aliens: ");
    scanf("%d", &num_aliens);
    printf("Enter the number of years to simulate: ");
    scanf("%d", &num_years);
    simulate_invasion(cities, num_aliens, num_years);
    return 0;
}