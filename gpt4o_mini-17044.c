//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_PLANETS 10
#define MAX_CREW 5
#define MAX_MISSIONS 3

typedef struct {
    char name[50];
    int distance; // distance from Earth
    char description[256];
} Planet;

typedef struct {
    char name[50];
    int health;
    int energy;
} CrewMember;

typedef struct {
    char missionName[50];
    int duration; // in days
    Planet targetPlanet;
} Mission;

void initialize_planets(Planet planets[]) {
    strcpy(planets[0].name, "Mars");
    planets[0].distance = 225; // in million km
    strcpy(planets[0].description, "The red planet, known for its rocky landscape.");

    strcpy(planets[1].name, "Jupiter");
    planets[1].distance = 778; // in million km
    strcpy(planets[1].description, "The largest planet in the solar system, known for its storms.");

    strcpy(planets[2].name, "Saturn");
    planets[2].distance = 1427;
    strcpy(planets[2].description, "Famous for its rings made of ice and rock particles.");

    // Add more planets as needed...
}

void initialize_crew(CrewMember crew[]) {
    for (int i = 0; i < MAX_CREW; i++) {
        sprintf(crew[i].name, "CrewMember%d", i + 1);
        crew[i].health = 100;
        crew[i].energy = 100;
    }
}

void display_planets(Planet planets[], int planet_count) {
    printf("\nPlanets Available for Exploration:\n");
    for (int i = 0; i < planet_count; i++) {
        printf("%d. %s - Distance: %d million km\n   Description: %s\n", 
               i + 1, planets[i].name, planets[i].distance, planets[i].description);
    }
}

void perform_mission(Mission* mission, CrewMember crew[], int crew_size) {
    printf("\nLaunching Mission: %s\n", mission->missionName);
    printf("Target Planet: %s\n", mission->targetPlanet.name);
    printf("Duration: %d days\n", mission->duration);

    for (int day = 1; day <= mission->duration; day++) {
        sleep(1); // Simulate passing of one day
        printf("Day %d: Crew status update\n", day);
        
        for (int i = 0; i < crew_size; i++) {
            crew[i].health -= (rand() % 5);   // Random health decrease
            crew[i].energy -= (rand() % 8);    // Random energy decrease
            printf("%s - Health: %d, Energy: %d\n", crew[i].name, crew[i].health, crew[i].energy);
        }
        
        printf("\n");
    }
    
    printf("Mission to %s completed!\n", mission->targetPlanet.name);
}

int main() {
    srand(time(NULL));
    
    Planet planets[MAX_PLANETS];
    initialize_planets(planets);

    CrewMember crew[MAX_CREW];
    initialize_crew(crew);

    display_planets(planets, 3); // Assuming 3 planets initialized

    Mission missions[MAX_MISSIONS];
    strcpy(missions[0].missionName, "Mars Exploration");
    missions[0].duration = 7; // Duration in days
    missions[0].targetPlanet = planets[0];  // Mars

    strcpy(missions[1].missionName, "Jupiter Expedition");
    missions[1].duration = 14; // Duration in days
    missions[1].targetPlanet = planets[1];  // Jupiter

    strcpy(missions[2].missionName, "Saturn Reconnaissance");
    missions[2].duration = 10; // Duration in days
    missions[2].targetPlanet = planets[2];  // Saturn

    int mission_choice;
    printf("Choose a mission to embark on (1-3): ");
    scanf("%d", &mission_choice);
    
    if (mission_choice >= 1 && mission_choice <= MAX_MISSIONS) {
        perform_mission(&missions[mission_choice - 1], crew, MAX_CREW);
    } else {
        printf("Invalid mission choice! Please choose a number between 1 and 3.\n");
    }

    return 0;
}