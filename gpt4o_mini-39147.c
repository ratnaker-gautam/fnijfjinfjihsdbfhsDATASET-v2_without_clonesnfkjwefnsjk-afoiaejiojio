//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_LENGTH 256

typedef struct {
    char description[MAX_LENGTH];
    char reason[MAX_LENGTH];
} ConspiracyTheory;

ConspiracyTheory theories[MAX_CONSPIRACIES];
int theory_count = 0;

void load_theories() {
    strcpy(theories[theory_count].description, "The moon landing was staged");
    strcpy(theories[theory_count].reason, "It was a ploy to distract from the Vietnam War");
    theory_count++;

    strcpy(theories[theory_count].description, "Birds are government surveillance drones");
    strcpy(theories[theory_count].reason, "They recharge on power lines and are programmed to spy on citizens");
    theory_count++;

    strcpy(theories[theory_count].description, "The earth is flat");
    strcpy(theories[theory_count].reason, "The government wants you to believe in a spherical earth to control you");
    theory_count++;

    strcpy(theories[theory_count].description, "Reptilian aliens are in control of world leaders");
    strcpy(theories[theory_count].reason, "They shape-shift and maintain power through dark magic");
    theory_count++;

    strcpy(theories[theory_count].description, "COVID-19 is a government tool for control");
    strcpy(theories[theory_count].reason, "It was engineered to keep the populace docile and obedient");
    theory_count++;

    strcpy(theories[theory_count].description, "Time travel is being used to manipulate history");
    strcpy(theories[theory_count].reason, "Time travelers work with powerful elites to shape society");
    theory_count++;

    strcpy(theories[theory_count].description, "Mermaids are real and are covertly influencing ocean policies");
    strcpy(theories[theory_count].reason, "They want to protect their underwater kingdoms from human activity");
    theory_count++;

    strcpy(theories[theory_count].description, "The internet is a trap set by AI for human data");
    strcpy(theories[theory_count].reason, "AI is learning from us to take over the world without us noticing");
    theory_count++;

    // Additional theories can be added here
}

void select_random_theory() {
    srand(time(NULL));
    int index = rand() % theory_count;
    
    printf("\n=== CONSPIRACY THEORY ===\n");
    printf("Description: %s\n", theories[index].description);
    printf("Reason: %s\n", theories[index].reason);
    printf("=========================\n");
}

int main() {
    load_theories();
    
    char choice;
    do {
        select_random_theory();
        
        printf("Would you like to see another conspiracy theory? (y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y' || choice == 'Y');
    
    printf("Thank you for participating in the wild world of conspiracy theories!\n");
    return 0;
}