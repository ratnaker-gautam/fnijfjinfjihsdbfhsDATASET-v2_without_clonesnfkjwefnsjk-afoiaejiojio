//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_SPECIES 50

typedef struct {
    char name[50];
    int intelligence;
    int technology;
} AlienSpecies;

typedef struct {
    char name[50];
    int distanceFromEarth;  // in light-years
    int potentialThreatLevel; // scale of 1-10
} Planet;

typedef struct {
    char description[100];
    float invasionProbability; // in percentage
} InvasionReport;

void initAlienSpecies(AlienSpecies *species, char *name, int intelligence, int technology) {
    snprintf(species->name, sizeof(species->name), "%s", name);
    species->intelligence = intelligence;
    species->technology = technology;
}

void initPlanet(Planet *planet, char *name, int distance, int threatLevel) {
    snprintf(planet->name, sizeof(planet->name), "%s", name);
    planet->distanceFromEarth = distance;
    planet->potentialThreatLevel = threatLevel;
}

float calculateInvasionProbability(AlienSpecies species, Planet planet) {
    float baseProbability = (float)species.intelligence * species.technology / 100.0;
    float distanceFactor = (float)planet.distanceFromEarth / 100.0;
    float threatFactor = (float)planet.potentialThreatLevel / 10.0;

    // Adjusting the base probability based on distance and threat level
    float invasionProbability = baseProbability * (1.0 - distanceFactor) * threatFactor * 100.0;
    
    // Limiting the probability to 0-100%
    if (invasionProbability < 0) invasionProbability = 0;
    if (invasionProbability > 100) invasionProbability = 100;

    return invasionProbability;
}

void generateInvasionReport(AlienSpecies species, Planet planet, InvasionReport *report) {
    report->invasionProbability = calculateInvasionProbability(species, planet);
    snprintf(report->description, sizeof(report->description), 
             "Invasion report for species %s on planet %s:\n- Distance from Earth: %d light-years\n- Threat Level: %d/10\n- Invasion Probability: %.2f%%", 
             species.name, planet.name, planet.distanceFromEarth, planet.potentialThreatLevel, report->invasionProbability);
}

void displayReport(InvasionReport report) {
    printf("%s\n", report.description);
}

int main() {
    srand(time(NULL));
    
    AlienSpecies species[MAX_SPECIES];
    Planet planets[MAX_PLANETS];
    InvasionReport report;

    // Initializing some alien species
    initAlienSpecies(&species[0], "Zygraxian", rand() % 101, rand() % 101);
    initAlienSpecies(&species[1], "Frelmoidian", rand() % 101, rand() % 101);

    // Initializing some planets
    initPlanet(&planets[0], "Alpha Centauri", rand() % 11 + 4, rand() % 11); // 4 to 14 light-years away
    initPlanet(&planets[1], "Betelgeuse", rand() % 101 + 300, rand() % 11); // 300 to 400 light-years away

    // Generate invasion reports
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            generateInvasionReport(species[i], planets[j], &report);
            displayReport(report);
            printf("\n");
        }
    }

    return 0;
}