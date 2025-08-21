//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int age;
    float haunt_score;
} Ghost;

Ghost ghosts[MAX_GHOULS] = {
    {"John Doe", 25, 8.5},
    {"Mary Smith", 30, 7.2},
    {"Peter Jones", 40, 9.1},
    {"Jane Doe", 22, 6.8},
    {"Thomas Smith", 50, 8.3}
};

int main() {
    int i, j, haunt_index;
    srand(time(NULL));

    // Spook the halls
    for (i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].haunt_score = rand() % 10 + ghosts[i].age;
    }

    // Choose a random ghost to haunt
    haunt_index = rand() % MAX_GHOULS;

    // Create a ghostly presence
    printf("A cold wind whispers through the halls...\n");
    printf("Suddenly, a door creaks open...\n");
    printf("A disembodied voice echoes through the house...\n");
    printf("The hairs on your neck stand on end...\n");
    printf("You feel a presence... a ghostly hand brushing against your skin...\n");

    // The ghost's appearance
    printf("Suddenly, a ghostly figure appears...\n");
    printf("It is %s, a %d-year-old with a haunt score of %.2f...\n", ghosts[haunt_index].name, ghosts[haunt_index].age, ghosts[haunt_index].haunt_score);

    // The ghost's interaction
    printf("The ghost speaks...\n");
    printf("It whispers secrets... or perhaps seeks your demise...\n");

    // The ghost's departure
    printf("The ghostly figure fades into the night...\n");
    printf("You are left alone... shaken and terrified...\n");

    return 0;
}