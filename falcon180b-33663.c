//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_ALIENS 1000
#define MAX_NUM_ATTACKS 100
#define MAX_NUM_CITIES 100

// Alien structure
typedef struct {
    int num_attacks;
    int num_cities;
} Alien;

// City structure
typedef struct {
    int population;
    int defense;
} City;

// Function to generate a random number
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random city
City rand_city() {
    City city;
    city.population = rand_num(1000, 10000);
    city.defense = rand_num(1, 10);
    return city;
}

// Function to generate a random alien
Alien rand_alien() {
    Alien alien;
    alien.num_attacks = rand_num(1, MAX_NUM_ATTACKS);
    alien.num_cities = rand_num(1, MAX_NUM_CITIES);
    return alien;
}

// Function to simulate an alien attack
int alien_attack(Alien alien, City city) {
    if (alien.num_attacks > city.defense) {
        printf("Alien %d successfully attacked city %d\n", alien.num_attacks, city.population);
        return 1;
    } else {
        printf("Alien %d failed to attack city %d\n", alien.num_attacks, city.population);
        return 0;
    }
}

// Function to simulate an alien invasion
void alien_invasion(int num_aliens, City cities[], int num_cities) {
    Alien aliens[MAX_NUM_ALIENS];
    for (int i = 0; i < num_aliens; i++) {
        aliens[i] = rand_alien();
    }
    for (int i = 0; i < num_aliens; i++) {
        int city_index = rand_num(0, num_cities - 1);
        City city = cities[city_index];
        alien_attack(aliens[i], city);
    }
}

// Function to print the invasion results
void print_results(int num_cities, City cities[], int num_attacks, int num_successful_attacks) {
    printf("Total cities: %d\n", num_cities);
    printf("Total attacks: %d\n", num_attacks);
    printf("Successful attacks: %d\n", num_successful_attacks);
    printf("Invasion success rate: %.2f%%\n", ((float)num_successful_attacks / num_attacks) * 100);
}

int main() {
    srand(time(0));

    // Initialize cities
    City cities[MAX_NUM_CITIES];
    for (int i = 0; i < MAX_NUM_CITIES; i++) {
        cities[i] = rand_city();
    }

    // Simulate alien invasion
    int num_aliens = rand_num(1, MAX_NUM_ALIENS);
    alien_invasion(num_aliens, cities, MAX_NUM_CITIES);

    // Print results
    int num_attacks = 0;
    int num_successful_attacks = 0;
    for (int i = 0; i < MAX_NUM_CITIES; i++) {
        if (cities[i].defense > 0) {
            num_attacks++;
            if (cities[i].population == 0) {
                num_successful_attacks++;
            }
        }
    }
    print_results(MAX_NUM_CITIES, cities, num_attacks, num_successful_attacks);

    return 0;
}