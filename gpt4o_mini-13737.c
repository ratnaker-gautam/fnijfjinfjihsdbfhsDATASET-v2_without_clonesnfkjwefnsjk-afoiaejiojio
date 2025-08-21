//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_UFO 10
#define MAX_YEAR 50

// Structure to hold UFO data
struct UFO {
    int sightings;
    int abductions;
};

// Function that calculates the probability of alien invasions
double calculate_probability(struct UFO ufo_data[], int size) {
    double total_sightings = 0;
    double total_abductions = 0;

    for(int i = 0; i < size; i++) {
        total_sightings += ufo_data[i].sightings;
        total_abductions += ufo_data[i].abductions;
    }

    if (total_sightings == 0) {
        return 0.0;
    }

    return (total_abductions / total_sightings) * 100;
}

// Function to simulate random UFO sightings and abductions over a number of years
void simulate_ufo_events(struct UFO ufo_data[], int years) {
    for(int i = 0; i < years; i++) {
        // Random sightings and abductions
        int sightings = rand() % MAX_UFO;
        int abductions = rand() % (sightings + 1); // Only generate abductions if there are sightings

        ufo_data[i].sightings = sightings;
        ufo_data[i].abductions = abductions;
    }
}

// Function to display UFO data
void display_ufo_data(struct UFO ufo_data[], int size) {
    printf("Year\tSightings\tAbductions\n");
    for(int i = 0; i < size; i++) {
        printf("%d\t%d\t\t%d\n", i + 1, ufo_data[i].sightings, ufo_data[i].abductions);
    }
}

int main() {
    srand(time(NULL));
    struct UFO ufo_data[MAX_YEAR];

    // Simulate UFO events for a certain number of years
    simulate_ufo_events(ufo_data, MAX_YEAR);
    
    // Display the generated UFO data
    display_ufo_data(ufo_data, MAX_YEAR);

    // Calculate and display the probability of alien invasions
    double invasion_probability = calculate_probability(ufo_data, MAX_YEAR);
    printf("Probability of Alien Invasion: %.2f%%\n", invasion_probability);

    // Analyze results
    if (invasion_probability > 50) {
        printf("Warning: High probability of an alien invasion detected!\n");
    } else if (invasion_probability > 20) {
        printf("Caution: Moderate chance of an alien invasion.\n");
    } else {
        printf("Low possibility of alien invasion. No need to panic!\n");
    }

    return 0;
}