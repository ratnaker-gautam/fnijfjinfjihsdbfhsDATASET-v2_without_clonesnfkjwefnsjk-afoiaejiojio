//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_FACTS 10
#define MAX_CHAR 100

// Structure to hold the components of a conspiracy theory
typedef struct {
    char subject[MAX_CHAR];
    char action[MAX_CHAR];
    char organization[MAX_CHAR];
    char goal[MAX_CHAR];
} ConspiracyTheory;

// Function to initialize the conspiracy theory components
void initTheories(ConspiracyTheory theories[]) {
    strcpy(theories[0].subject, "The King");
    strcpy(theories[0].action, "is secretly a dragon");
    strcpy(theories[0].organization, "The Guild of Scribes");
    strcpy(theories[0].goal, "to control the minds of the common folk");

    strcpy(theories[1].subject, "The Queen");
    strcpy(theories[1].action, "conducts rituals under the full moon");
    strcpy(theories[1].organization, "The Brotherhood of Sorcery");
    strcpy(theories[1].goal, "to summon dark forces to overthrow the throne");

    strcpy(theories[2].subject, "The Knights");
    strcpy(theories[2].action, "worship an ancient relic");
    strcpy(theories[2].organization, "The Order of the Silver Shield");
    strcpy(theories[2].goal, "to resurrect the forgotten god of war");

    strcpy(theories[3].subject, "The Jesters");
    strcpy(theories[3].action, "have been trained as spies");
    strcpy(theories[3].organization, "The League of Laugh");
    strcpy(theories[3].goal, "to gather secrets and expose the royal scandals");

    strcpy(theories[4].subject, "The Alchemists");
    strcpy(theories[4].action, "are creating a potion for eternal youth");
    strcpy(theories[4].organization, "The Society of Eternal Life");
    strcpy(theories[4].goal, "to enslave the nobility");

    strcpy(theories[5].subject, "The Bard");
    strcpy(theories[5].action, "writes subversive lyrics");
    strcpy(theories[5].organization, "The Guild of Troubadours");
    strcpy(theories[5].goal, "to incite rebellion against tyranny");

    strcpy(theories[6].subject, "The Merchants");
    strcpy(theories[6].action, "control the flow of gold");
    strcpy(theories[6].organization, "The Circle of Coin");
    strcpy(theories[6].goal, "to manipulate the economy for greater power");

    strcpy(theories[7].subject, "The Peasants");
    strcpy(theories[7].action, "hide ancient scrolls");
    strcpy(theories[7].organization, "The Brotherhood of the Fields");
    strcpy(theories[7].goal, "to preserve the true history of the land");

    strcpy(theories[8].subject, "The Wizards");
    strcpy(theories[8].action, "conspire with the stars");
    strcpy(theories[8].organization, "The Celestial Council");
    strcpy(theories[8].goal, "to realign the cosmic powers in their favor");

    strcpy(theories[9].subject, "The Healers");
    strcpy(theories[9].action, "administer poisons disguised as cures");
    strcpy(theories[9].organization, "The Guild of Remedy");
    strcpy(theories[9].goal, "to control the fate of the populace through sickness");
}

// Function to generate a random conspiracy theory
void generateConspiracyTheory(ConspiracyTheory theories[]) {
    srand(time(0)); // Seed the random number generator
    int random_index = rand() % MAX_THEORIES; // Generate a random index
    printf("Hearken! A Most Peculiar Conspiracy: \n");
    printf("%s %s orchestrated by %s\n", 
           theories[random_index].subject, 
           theories[random_index].action, 
           theories[random_index].organization);
    printf("Their dastardly goal: %s\n", theories[random_index].goal);
}

int main() {
    ConspiracyTheory theories[MAX_THEORIES];
    initTheories(theories);

    char continue_choice;
    do {
        generateConspiracyTheory(theories);
        printf("\nWouldst thou like to hear another conspiracy theory? (y/n): ");
        scanf(" %c", &continue_choice);
    } while (continue_choice == 'y' || continue_choice == 'Y');

    printf("Fare thee well! May thy path be shrouded in mystery!\n");
    return 0;
}