//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

char *agents[] = {
    "aliens", "academics", "lizard people", 
    "secret societies", "corporate giants", 
    "time travelers", "astrology enthusiasts", 
    "pigeon spies", "underwater civilizations", 
    "the Illuminati"
};

char *events[] = {
    "the moon landing", "the Bermuda Triangle", 
    "the fall of the Berlin Wall", "the internet's rise", 
    "the stock market crash", 
    "the disappearance of the dinosaurs", 
    "the Great Pyramids' construction", 
    "the Titanic sinking", "9/11", 
    "COVID-19 pandemic"
};

char *secret_locations[] = {
    "Antarctica", "Area 51", "the bottom of the ocean", 
    "the inner world", "the dark side of the moon", 
    "New Mexico", "a secret base in the Himalayas", 
    "the lost city of Atlantis", "the Amazon Rainforest", 
    "the Tower of Pisa"
};

char *hidden_agendas[] = {
    "to control the population", "to harvest souls", 
    "to create a new world order", "to manipulate the climate", 
    "to keep ancient knowledge hidden", 
    "to integrate humans with AI", "to revive the dinosaurs", 
    "to dominate space travel", "to exploit psychic powers", 
    "to replace human leaders with clones"
};

// Function to generate a random conspiracy theory
void generateTheory(char *theory) {
    int agentIndex = rand() % (sizeof(agents) / sizeof(agents[0]));
    int eventIndex = rand() % (sizeof(events) / sizeof(events[0]));
    int locationIndex = rand() % (sizeof(secret_locations) / sizeof(secret_locations[0]));
    int agendaIndex = rand() % (sizeof(hidden_agendas) / sizeof(hidden_agendas[0]));

    snprintf(theory, MAX_LENGTH, 
        "It's been revealed that %s orchestrated %s to distract humanity from %s, "
        "so that they can %s and maintain control over us all. "
        "Keep your eyes open for the truth hiding in plain sight!", 
        agents[agentIndex], events[eventIndex], 
        secret_locations[locationIndex], hidden_agendas[agendaIndex]);
}

// Function to print a list of conspiracy theories
void printConspiracyTheories() {
    printf("Generating Conspiracy Theories...\n");
    printf("===================================\n");
    char theory[MAX_LENGTH];
    for (int i = 0; i < MAX_THEORIES; i++) {
        generateTheory(theory);
        printf("Theory %d: %s\n\n", i + 1, theory);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    printConspiracyTheories();

    return 0;
}