//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_COUNT 1000
#define ALIEN_EVENT_PROBABILITY 0.1
#define ATTACK_ENCOUNTER_PROBABILITY 0.5
#define DAYS_OF_INVASION 30

typedef struct {
    int day;
    int encounterCount;
    float invasionProbability;
} InvasionReport;

void simulateInvasion(InvasionReport report[], int days) {
    srand((unsigned int)time(NULL));
    
    for (int i = 0; i < days; ++i) {
        report[i].day = i + 1;
        report[i].encounterCount = 0;

        // Simulate encounters for this day
        for (int j = 0; j < MAX_COUNT; ++j) {
            float randomValue = (float)rand() / RAND_MAX;
            if (randomValue < ALIEN_EVENT_PROBABILITY) {
                report[i].encounterCount++;
            }
        }

        // Calculate invasion probability based on encounters
        report[i].invasionProbability = (float)report[i].encounterCount / MAX_COUNT;

        // Increased chances if any encounter happens
        if (report[i].invasionProbability > 0) {
            if (((float)rand() / RAND_MAX) < ATTACK_ENCOUNTER_PROBABILITY) {
                printf("Day %2d: Aliens are attacking! Encounters: %d, Invasion Probability: %.2f%%\n",
                       report[i].day, report[i].encounterCount, report[i].invasionProbability * 100);
            } else {
                printf("Day %2d: Aliens sighted! Encounters: %d, Invasion Probability: %.2f%%\n",
                       report[i].day, report[i].encounterCount, report[i].invasionProbability * 100);
            }
        } else {
            printf("Day %2d: No alien sightings. Invasion Probability: %.2f%%\n",
                   report[i].day, report[i].invasionProbability * 100);
        }
    }
}

void generateReport(InvasionReport report[], int days) {
    printf("\nInvasion Report Summary:\n");
    printf("-------------------------------------------------\n");
    printf("%-5s %-17s %-23s\n", "Day", "Encounters", "Invasion Probability (%)");
    printf("-------------------------------------------------\n");
    
    for (int i = 0; i < days; ++i) {
        printf("%-5d %-17d %-23.2f\n", report[i].day, report[i].encounterCount,
               report[i].invasionProbability * 100);
    }
    printf("-------------------------------------------------\n");
}

int main() {
    InvasionReport report[DAYS_OF_INVASION];

    printf("Alien Invasion Probability Simulation\n");
    printf("======================================\n");
    
    simulateInvasion(report, DAYS_OF_INVASION);

    generateReport(report, DAYS_OF_INVASION);

    return 0;
}