//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_POPULATION 1000000
#define MAX_ALIEN_BREEDING_RATE 10
#define MAX_ABDUCTIONS 100

typedef struct {
    int human_population;
    int alien_population;
    float alien_breeding_rate; // represents the rate of aliens breeding
} Planet;

void init_planet(Planet *planet, int humans, int aliens, float breeding_rate) {
    planet->human_population = humans > MAX_POPULATION ? MAX_POPULATION : humans;
    planet->alien_population = aliens >= 0 ? aliens : 0; // cannot have negative aliens
    planet->alien_breeding_rate = breeding_rate >= 0 && breeding_rate <= MAX_ALIEN_BREEDING_RATE
                                   ? breeding_rate
                                   : 1.0; // default breeding rate
}

float calculate_invasion_probability(Planet *planet) {
    // Probability is influenced by the ratio of alien population to human population,
    // and alien breeding rate.
    if (planet->human_population == 0) return 1.0; // all humans gone, invasion certain
    float ratio = (float)planet->alien_population / (float)planet->human_population;
    
    // Increasing population increases invasion likelihood 
    // but also factors in alien breeding rates.
    return ratio * planet->alien_breeding_rate / 10.0; 
}

void alien_infect_humans(Planet *planet, int abductions) {
    int successful_abductions = 0;
    
    for (int i = 0; i < abductions; i++) {
        // Randomly decide if an abduction happens based on alien population
        if ((rand() % (MAX_POPULATION / (planet->human_population + 1))) < planet->alien_population) {
            successful_abductions++;
            planet->human_population--; // one human abducted
            planet->alien_population++; // alien numbers grow
        }
    }
    
    printf("Successful abductions this round: %d\n", successful_abductions);
}

void simulate_invasion(Planet *planet) {
    int step_count = 10; // Simulate for 10 steps
    srand(time(0)); // Seed RNG
    
    for (int i = 0; i < step_count; i++) {
        printf("\nStep %d: Humans: %d, Aliens: %d\n", i + 1, planet->human_population, planet->alien_population);
        
        float probability = calculate_invasion_probability(planet);
        printf("Invasion Probability: %.2f\n", probability);
        
        // Abductions based on some random factor influenced by the current states
        int abductions = (rand() % MAX_ABDUCTIONS) + 1; // between 1 and 100
        alien_infect_humans(planet, abductions);
        
        if (planet->human_population <= 0) {
            printf("All humans have been abducted. The planet is now theirs.\n");
            break;
        }
    }
}

int main() {
    Planet earth;
    
    // Initializing the planet with arbitrary values
    init_planet(&earth, 10000, 50, 5.0); 
    
    printf("Starting the Alien Invasion Simulation...\n");
    simulate_invasion(&earth);
    
    return 0;
}