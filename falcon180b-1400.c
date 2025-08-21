//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_UNIVERSE 1000
#define MAX_ALIEN_RACES 100
#define MAX_ALIEN_SHIPS 1000
#define MAX_ALIEN_TECHNOLOGY 100
#define MAX_DEFENSES 100
#define MAX_INVASIONS 100

typedef struct {
    char name[50];
    int technology;
    int aggression;
} AlienRace;

typedef struct {
    char name[50];
    int defense;
} Defense;

AlienRace aliens[MAX_ALIEN_RACES];
Defense defenses[MAX_DEFENSES];
int numAliens = 0;
int numDefenses = 0;
int numInvasions = 0;

void generateUniverse() {
    srand(time(NULL));
    for (int i = 0; i < MAX_UNIVERSE; i++) {
        char universeName[50];
        sprintf(universeName, "Universe %d", i + 1);
        printf("%s has been generated.\n", universeName);
    }
}

void generateAlienRace() {
    printf("Enter the name of the alien race: ");
    scanf("%s", aliens[numAliens].name);
    printf("Enter the technology level (1-100): ");
    scanf("%d", &aliens[numAliens].technology);
    printf("Enter the aggression level (1-100): ");
    scanf("%d", &aliens[numAliens].aggression);
    numAliens++;
}

void generateDefense() {
    printf("Enter the name of the defense system: ");
    scanf("%s", defenses[numDefenses].name);
    printf("Enter the defense level (1-100): ");
    scanf("%d", &defenses[numDefenses].defense);
    numDefenses++;
}

void generateInvasion() {
    int alienIndex = rand() % numAliens;
    int defenseIndex = rand() % numDefenses;

    printf("Invasion by %s on %s\n", aliens[alienIndex].name, defenses[defenseIndex].name);

    if (aliens[alienIndex].technology > defenses[defenseIndex].defense) {
        printf("Invasion successful!\n");
        numInvasions++;
    } else {
        printf("Invasion failed.\n");
    }
}

int main() {
    generateUniverse();

    for (int i = 0; i < MAX_ALIEN_RACES; i++) {
        generateAlienRace();
    }

    for (int i = 0; i < MAX_DEFENSES; i++) {
        generateDefense();
    }

    for (int i = 0; i < MAX_INVASIONS; i++) {
        generateInvasion();
    }

    printf("Number of successful invasions: %d\n", numInvasions);

    return 0;
}