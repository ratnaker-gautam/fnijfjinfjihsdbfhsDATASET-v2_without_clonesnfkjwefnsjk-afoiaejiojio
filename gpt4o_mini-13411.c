//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Galactic Constants
#define MAX_PLANETS 5
#define MAX_MISSIONS 3
#define MAX_CREW 4

typedef struct {
    char name[50];
    char type[30];
    float distance; // Distance in light years
} Planet;

typedef struct {
    char missionName[50];
    char description[100];
    Planet destination;
    int successProbability; // percentage
} Mission;

typedef struct {
    char name[50];
    int experience; // in years
    char role[30];
} CrewMember;

typedef struct {
    CrewMember crew[MAX_CREW];
    int crewCount;
    int fuel;
} Spaceship;

// Function Prototypes
void initializePlanets(Planet planets[]);
void displayPlanets(Planet planets[]);
void assignMission(Mission *mission, Planet planets[]);
void launchMission(Mission *mission, Spaceship *ship);
void createCrew(Spaceship *ship);
void displayCrew(Spaceship ship);
int calculateSuccess(Mission mission);

int main() {
    srand(time(0)); // Seed for randomness
    Planet planets[MAX_PLANETS];
    Mission currentMission;
    Spaceship starship = { .crewCount = 0, .fuel = 100 };

    initializePlanets(planets);
    displayPlanets(planets);
    
    createCrew(&starship);
    displayCrew(starship);
    
    assignMission(&currentMission, planets);
    launchMission(&currentMission, &starship);

    return 0;
}

void initializePlanets(Planet planets[]) {
    strcpy(planets[0].name, "Zylox");
    strcpy(planets[0].type, "Gas Giant");
    planets[0].distance = 15.2;

    strcpy(planets[1].name, "Epsilon Prime");
    strcpy(planets[1].type, "Terrestrial");
    planets[1].distance = 12.5;

    strcpy(planets[2].name, "Cryon");
    strcpy(planets[2].type, "Ice World");
    planets[2].distance = 7.8;

    strcpy(planets[3].name, "Voltrax");
    strcpy(planets[3].type, "Volcanic");
    planets[3].distance = 20.3;

    strcpy(planets[4].name, "Aquaterra");
    strcpy(planets[4].type, "Oceanic");
    planets[4].distance = 18.1;
}

void displayPlanets(Planet planets[]) {
    printf("=== Galactic Chart ===\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Planet: %s\n", planets[i].name);
        printf("Type: %s\n", planets[i].type);
        printf("Distance: %.2f light years\n\n", planets[i].distance);
    }
}

void assignMission(Mission *mission, Planet planets[]) {
    int missionIndex = rand() % MAX_MISSIONS;
    switch(missionIndex) {
        case 0:
            strcpy(mission->missionName, "Retrieve the Cosmic Artifact");
            strcpy(mission->description, "A mysterious object has been located on Zylox.");
            mission->destination = planets[0];
            mission->successProbability = 70;
            break;
        case 1:
            strcpy(mission->missionName, "Negotiate Peace with Epsilon Prime");
            strcpy(mission->description, "Tensions are rising. You must negotiate peace.");
            mission->destination = planets[1];
            mission->successProbability = 60;
            break;
        case 2:
            strcpy(mission->missionName, "Explore the Depths of Aquaterra");
            strcpy(mission->description, "The ocean world hides many secrets.");
            mission->destination = planets[4];
            mission->successProbability = 50;
            break;
    }
}

void launchMission(Mission *mission, Spaceship *ship) {
    printf("\n=== Mission Launch ===\n");
    printf("Mission Name: %s\n", mission->missionName);
    printf("Description: %s\n", mission->description);
    printf("Destination: %s\n", mission->destination.name);
    printf("Success Probability: %d%%\n", mission->successProbability);
    
    if(ship->fuel < 20) {
        printf("Not enough fuel to launch mission. Refuel required!\n");
        return;
    }
    
    ship->fuel -= 20; // Reduce fuel for the mission
    int success = calculateSuccess(*mission);
    
    if(success) {
        printf("Mission Successful! You've achieved your objective.\n");
    } else {
        printf("Mission Failed! Return to base for repairs.\n");
    }
}

void createCrew(Spaceship *ship) {
    strcpy(ship->crew[0].name, "Captain Astra");
    ship->crew[0].experience = 10;
    strcpy(ship->crew[0].role, "Captain");

    strcpy(ship->crew[1].name, "Navigator Orion");
    ship->crew[1].experience = 8;
    strcpy(ship->crew[1].role, "Navigator");

    strcpy(ship->crew[2].name, "Engineer Vega");
    ship->crew[2].experience = 6;
    strcpy(ship->crew[2].role, "Engineer");

    strcpy(ship->crew[3].name, "Biologist Lyra");
    ship->crew[3].experience = 5;
    strcpy(ship->crew[3].role, "Biologist");

    ship->crewCount = MAX_CREW;
}

void displayCrew(Spaceship ship) {
    printf("\n=== Crew Manifest ===\n");
    for (int i = 0; i < ship.crewCount; i++) {
        printf("Name: %s\n", ship.crew[i].name);
        printf("Experience: %d years\n", ship.crew[i].experience);
        printf("Role: %s\n\n", ship.crew[i].role);
    }
}

int calculateSuccess(Mission mission) {
    int roll = rand() % 100;
    return roll < mission.successProbability;
}