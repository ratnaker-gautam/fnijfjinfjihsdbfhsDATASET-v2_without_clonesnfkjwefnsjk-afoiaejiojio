//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_THEORIES 10
#define MAX_ACTORS 20
#define MAX_LOCATIONS 10

typedef struct {
    char name[MAX_LOCATIONS];
    int population;
    int gdp;
} Location;

typedef struct {
    char name[MAX_ACTORS];
    int age;
    int influence;
} Actor;

typedef struct {
    char name[MAX_THEORIES];
    int complexity;
    int believability;
} Theory;

typedef struct {
    char name[MAX_CONSPIRACIES];
    int actors_involved;
    int locations_involved;
    int theories_involved;
} Conspiracy;

void generate_theory(Theory *theory) {
    theory->complexity = rand() % 101;
    theory->believability = rand() % 101;
    strcpy(theory->name, "Theory ");
    int i;
    for (i = 0; i < strlen(theory->name); i++) {
        theory->name[i] = rand() % 26 + 'a';
    }
}

void generate_actor(Actor *actor) {
    actor->age = rand() % 101;
    actor->influence = rand() % 101;
    strcpy(actor->name, "Actor ");
    int i;
    for (i = 0; i < strlen(actor->name); i++) {
        actor->name[i] = rand() % 26 + 'a';
    }
}

void generate_location(Location *location) {
    location->population = rand() % 101;
    location->gdp = rand() % 101;
    strcpy(location->name, "Location ");
    int i;
    for (i = 0; i < strlen(location->name); i++) {
        location->name[i] = rand() % 26 + 'a';
    }
}

void generate_conspiracy(Conspiracy *conspiracy) {
    conspiracy->actors_involved = rand() % MAX_ACTORS;
    conspiracy->locations_involved = rand() % MAX_LOCATIONS;
    conspiracy->theories_involved = rand() % MAX_THEORIES;
    strcpy(conspiracy->name, "Conspiracy ");
    int i;
    for (i = 0; i < strlen(conspiracy->name); i++) {
        conspiracy->name[i] = rand() % 26 + 'a';
    }
}

int main() {
    srand(time(NULL));
    Conspiracy conspiracy;
    generate_conspiracy(&conspiracy);
    printf("The %s conspiracy involves %d actors, %d locations, and %d theories.\n", conspiracy.name, conspiracy.actors_involved, conspiracy.locations_involved, conspiracy.theories_involved);
    return 0;
}