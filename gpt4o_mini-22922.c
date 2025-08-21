//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 30
#define MAX_LOCATIONS 5
#define ALIEN_BASE_CHANCE 15 // Base chance of invasion in percentage
#define ANOMALY_FACTOR 5      // Factor to increase chance due to anomalies

typedef struct {
    char name[20];
    int invasion_chance;     // Invasion chance as a percentage
} Location;

void initialize_locations(Location *locations) {
    const char *names[MAX_LOCATIONS] = {
        "New York",
        "Tokyo",
        "Paris",
        "London",
        "Sydney"
    };

    for (int i = 0; i < MAX_LOCATIONS; i++) {
        snprintf(locations[i].name, sizeof(locations[i].name), "%s", names[i]);
        locations[i].invasion_chance = ALIEN_BASE_CHANCE;
    }
}

void simulate_anomaly(Location *location) {
    int anomaly_effect = rand() % ANOMALY_FACTOR + 1; // Random effect between 1 and 5
    location->invasion_chance += anomaly_effect;
    if (location->invasion_chance > 100) {
        location->invasion_chance = 100; // Max cap at 100
    }
    printf("Anomaly detected in %s! Invasion chance increased by %d%%.\n", 
           location->name, anomaly_effect);
}

int calculate_probability(Location *locations, int day) {
    int total_probability = 0;

    for (int i = 0; i < MAX_LOCATIONS; i++) {
        int daily_probability = rand() % 100;
        if (daily_probability < locations[i].invasion_chance) {
            printf("Alert! Invasion in %s on day %d!\n", locations[i].name, day);
        } else {
            printf("%s is safe on day %d.\n", locations[i].name, day);
        }
        total_probability += locations[i].invasion_chance;
    }

    return total_probability / MAX_LOCATIONS; // Return average invasion probability
}

void display_weekly_report(Location *locations, int day) {
    printf("\n--- Weekly Report (Week starting day %d) ---\n", day);
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        printf("Location: %s, Invasion Chance: %d%%\n", 
               locations[i].name, locations[i].invasion_chance);
    }
    printf("------------------------------------------\n");
}

int main() {
    srand(time(NULL)); // Seed random number generator
    Location locations[MAX_LOCATIONS];
    initialize_locations(locations);

    for (int day = 1; day <= MAX_DAYS; day++) {
        printf("\nDay %d\n", day);

        // Randomly simulate an anomaly
        if (rand() % 10 < 3) { // 30% chance of an anomaly
            int location_index = rand() % MAX_LOCATIONS;
            simulate_anomaly(&locations[location_index]);
        }

        int average_probability = calculate_probability(locations, day);
        printf("Average Invasion Probability: %d%%\n", average_probability);

        // Weekly report every 7 days
        if (day % 7 == 0) {
            display_weekly_report(locations, day);
        }
    }

    printf("\nEnd of simulation.\n");
    return 0;
}