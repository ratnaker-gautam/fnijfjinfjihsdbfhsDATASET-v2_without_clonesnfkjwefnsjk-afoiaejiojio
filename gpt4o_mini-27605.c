//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SITES 10
#define MAX_ENTITIES 100

// Structure to hold information about each site
typedef struct {
    char name[50];
    int population;
    int aliens_present;
} Site;

// Function declarations
void initialize_sites(Site sites[], int num_sites);
void display_sites(Site sites[], int num_sites);
void calculate_probabilities(Site sites[], int num_sites);
void simulate_invasion(Site sites[], int num_sites);
double calculate_invasion_probability(Site site);
void report_invasion(Site site, double probability);

// Entry point of the program
int main() {
    srand(time(0));  // Seed for random number generation

    Site sites[MAX_SITES];
    int num_sites = MAX_SITES;

    printf("Alien Invasion Probability Calculator\n");
    printf("--------------------------------------\n");

    // Initialize sites with random data
    initialize_sites(sites, num_sites);
    
    // Display site details
    display_sites(sites, num_sites);
    
    // Calculate and display invasion probabilities
    calculate_probabilities(sites, num_sites);
    
    // Simulate invasion based on probabilities
    simulate_invasion(sites, num_sites);

    return 0;
}

// Function to initialize the site data
void initialize_sites(Site sites[], int num_sites) {
    for(int i = 0; i < num_sites; i++) {
        snprintf(sites[i].name, sizeof(sites[i].name), "Site %d", i + 1);
        sites[i].population = rand() % 1000 + 500; // Populations between 500 and 1500
        sites[i].aliens_present = rand() % 50; // Aliens between 0 and 50
    }
}

// Function to display site details
void display_sites(Site sites[], int num_sites) {
    printf("Sites and their data:\n");
    printf("--------------------------------------------------\n");
    printf("%-15s %-15s %-15s\n", "Site Name", "Population", "Aliens Present");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < num_sites; i++) {
        printf("%-15s %-15d %-15d\n", sites[i].name, sites[i].population, sites[i].aliens_present);
    }
    printf("--------------------------------------------------\n");
}

// Function to calculate and display invasion probabilities
void calculate_probabilities(Site sites[], int num_sites) {
    printf("Invasion Probabilities:\n");
    printf("--------------------------------------------------\n");
    printf("%-15s %-15s\n", "Site Name", "Invasion Probability");
    printf("--------------------------------------------------\n");
    
    for (int i = 0; i < num_sites; i++) {
        double probability = calculate_invasion_probability(sites[i]);
        printf("%-15s %-15.2f%%\n", sites[i].name, probability * 100);
    }
    printf("--------------------------------------------------\n");
}

// Function to calculate the invasion probability of a site
double calculate_invasion_probability(Site site) {
    double base_probability = 0.05; // Base probability of invasion
    double alien_factor = (double)site.aliens_present / site.population;
    return base_probability + (alien_factor * 0.1); // Adjusted for alien presence
}

// Function to simulate the invasion based on calculated probabilities
void simulate_invasion(Site sites[], int num_sites) {
    printf("Simulating Invasion...\n");
    printf("--------------------------------------------------\n");
    
    for (int i = 0; i < num_sites; i++) {
        double probability = calculate_invasion_probability(sites[i]);
        double random_chance = (double)rand() / RAND_MAX;

        if (random_chance < probability) {
            report_invasion(sites[i], probability);
        } else {
            printf("%s: No invasion detected (Probability: %.2f%%)\n", sites[i].name, probability * 100);
        }
    }
    printf("--------------------------------------------------\n");
}

// Function to report an invasion if it occurs
void report_invasion(Site site, double probability) {
    printf("%s: Invasion detected! (Probability: %.2f%% with %d aliens present)\n", site.name, probability * 100, site.aliens_present);
}