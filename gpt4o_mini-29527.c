//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

// Structure to hold a conspiracy theory
typedef struct {
    char* description;
    char* keywords[5]; // Five keywords related to the theory
    int keyword_count;
} ConspiracyTheory;

// Array of theories
ConspiracyTheory theories[MAX_THEORIES];

// Function to generate a random number between min and max
int random_between(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Function to initialize conspiracy theories
void initialize_theories() {
    theories[0].description = "The moon landing was staged in a Hollywood basement to distract from the Vietnam War.";
    theories[0].keywords[0] = "moon landing";
    theories[0].keywords[1] = "Hollywood";
    theories[0].keywords[2] = "Vietnam War";
    theories[0].keywords[3] = "distraction";
    theories[0].keywords[4] = "";
    theories[0].keyword_count = 3;

    theories[1].description = "Birds are actually government drones used to spy on the population.";
    theories[1].keywords[0] = "birds";
    theories[1].keywords[1] = "drones";
    theories[1].keywords[2] = "government";
    theories[1].keywords[3] = "spy";
    theories[1].keywords[4] = "";
    theories[1].keyword_count = 4;

    theories[2].description = "The Great Pyramid of Giza was built by extraterrestrial beings as a power source.";
    theories[2].keywords[0] = "Great Pyramid of Giza";
    theories[2].keywords[1] = "extraterrestrial";
    theories[2].keywords[2] = "power source";
    theories[2].keywords[3] = "";
    theories[2].keywords[4] = "";
    theories[2].keyword_count = 3;

    theories[3].description = "The government controls the weather using advanced technology hidden in the clouds.";
    theories[3].keywords[0] = "government";
    theories[3].keywords[1] = "weather control";
    theories[3].keywords[2] = "technology";
    theories[3].keywords[3] = "clouds";
    theories[3].keywords[4] = "";
    theories[3].keyword_count = 4;

    theories[4].description = "Vaccines contain microchips that allow the government to track your movements.";
    theories[4].keywords[0] = "vaccines";
    theories[4].keywords[1] = "microchips";
    theories[4].keywords[2] = "tracking";
    theories[4].keywords[3] = "government";
    theories[4].keywords[4] = "";
    theories[4].keyword_count = 4;

    theories[5].description = "The world is secretly run by a group of reptilian shapeshifters.";
    theories[5].keywords[0] = "reptilians";
    theories[5].keywords[1] = "shapeshifters";
    theories[5].keywords[2] = "government";
    theories[5].keywords[3] = "secret society";
    theories[5].keywords[4] = "";
    theories[5].keyword_count = 4;

    theories[6].description = "The Titanic sinking was an insurance scam by the owners.";
    theories[6].keywords[0] = "Titanic";
    theories[6].keywords[1] = "insurance scam";
    theories[6].keywords[2] = "owners";
    theories[6].keywords[3] = "";
    theories[6].keywords[4] = "";
    theories[6].keyword_count = 2;

    theories[7].description = "5G technology is a tool for mind control created by powerful elites.";
    theories[7].keywords[0] = "5G";
    theories[7].keywords[1] = "mind control";
    theories[7].keywords[2] = "elites";
    theories[7].keywords[3] = "";
    theories[7].keywords[4] = "";
    theories[7].keyword_count = 3;

    theories[8].description = "Large corporations are planning to use AI to take over the world.";
    theories[8].keywords[0] = "large corporations";
    theories[8].keywords[1] = "AI";
    theories[8].keywords[2] = "world takeover";
    theories[8].keywords[3] = "";
    theories[8].keywords[4] = "";
    theories[8].keyword_count = 3;

    theories[9].description = "The cryptocurrency market is a manipulation scheme to steal regular people's money.";
    theories[9].keywords[0] = "cryptocurrency";
    theories[9].keywords[1] = "manipulation";
    theories[9].keywords[2] = "steal";
    theories[9].keywords[3] = "regular people";
    theories[9].keywords[4] = "";
    theories[9].keyword_count = 4;
}

// Function to generate and display a random conspiracy theory
void generate_random_theory() {
    int index = random_between(0, MAX_THEORIES - 1);
    printf("🚨 Conspiracy Theory Alert! 🚨\n");
    printf("Theory: %s\n", theories[index].description);
    printf("Keywords: ");
    
    for (int i = 0; i < theories[index].keyword_count; i++) {
        if (strlen(theories[index].keywords[i]) > 0) {
            printf("%s", theories[index].keywords[i]);
            if (i < theories[index].keyword_count - 1) {
                printf(", ");
            }
        }
    }
    
    printf("\n\n");
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator
    initialize_theories(); // Initialize the theories
    
    char user_input[10];
    
    do {
        generate_random_theory();
        printf("Would you like to generate another theory? (yes/no): ");
        fgets(user_input, sizeof(user_input), stdin);
        user_input[strcspn(user_input, "\n")] = '\0'; // Remove newline character
    } while (strcmp(user_input, "yes") == 0);
    
    printf("Thank you for exploring the conspiracy theories!\n");
    return 0;
}