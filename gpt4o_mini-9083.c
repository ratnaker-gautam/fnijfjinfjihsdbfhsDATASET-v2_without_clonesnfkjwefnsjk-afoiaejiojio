//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 100
#define MAX_DETAIL 256

// Structure to hold conspiracy theories
typedef struct {
    char title[MAX_DETAIL];
    char detail[MAX_DETAIL];
} ConspiracyTheory;

// Function declarations
void generateConspiracyTheory(ConspiracyTheory *theories, int index);
void printConspiracyTheory(ConspiracyTheory *theory);
void initializeTheories(ConspiracyTheory *theories);

int main() {
    srand(time(0)); // Seed the random number generator
    ConspiracyTheory theories[MAX_THEORIES];
    initializeTheories(theories); // Initialize our conspiracy theories

    for (int i = 0; i < MAX_THEORIES; i++) {
        generateConspiracyTheory(theories, i); // Generate a conspiracy theory
    }

    printf("Random Conspiracy Theories:\n");
    for (int i = 0; i < MAX_THEORIES; i++) {
        printConspiracyTheory(&theories[i]); // Print all conspiracy theories
    }

    return 0;
}

void initializeTheories(ConspiracyTheory *theories) {
    // Basic conspiracy theory titles
    const char *titles[] = {
        "The Moon Landing was Faked",
        "Aliens Control the Government",
        "Birds are Surveillance Drones",
        "The Earth is Flat",
        "Lizard People Rule the World",
        "The Illuminati are Real",
        "Vaccines are Mind Control Agents",
        "TIME Travel is Used by the Elite",
        "Bigfoot is the Guardian of Secrets",
        "The COVID-19 Virus was Engineered"
    };

    // Basic conspiracy theory details
    const char *details[] = {
        "Experts believe the footage was altered to hide the truth.",
        "Evidence points to an alien agenda to control humanity.",
        "The government has replaced organic birds with drones.",
        "Flat Earth supporters debate the shape of our planet vigorously.",
        "Reports suggest that shape-shifting lizards influence policy decisions.",
        "Numerous symbols hidden in plain sight hint at their existence.",
        "Scientists assert that vaccines are used to manipulate the population.",
        "Historical documents showcase attempts at time manipulation by elites.",
        "Folklore and sightings suggest that Bigfoot guards ancient knowledge.",
        "Whistleblowers reveal that the virus was created as a bioweapon."
    };

    // Initialize the theories array with titles and details
    for (int i = 0; i < MAX_THEORIES; i++) {
        strcpy(theories[i].title, titles[rand() % (sizeof(titles) / sizeof(titles[0]))]);
        strcpy(theories[i].detail, details[rand() % (sizeof(details) / sizeof(details[0]))]);
    }
}

void generateConspiracyTheory(ConspiracyTheory *theories, int index) {
    // Introduce an element of randomness to the details
    const char *additionalDetails[] = {
        "This has been covered up by the mainstream media.",
        "Only a handful of people know the truth about this.",
        "There are hidden documents that support this theory.",
        "Studies show a correlation between these patterns and public interests.",
        "The public has been distracted by other events.",
        "Social media plays a large role in spreading this information.",
    };

    // Combine the original details with random add-ons
    char buffer[MAX_DETAIL * 2];
    snprintf(buffer, sizeof(buffer), "%s %s", theories[index].detail, additionalDetails[rand() % (sizeof(additionalDetails) / sizeof(additionalDetails[0]))]);
    strncpy(theories[index].detail, buffer, MAX_DETAIL - 1);
}

void printConspiracyTheory(ConspiracyTheory *theory) {
    printf("Conspiracy Theory: %s\n", theory->title);
    printf("Detail: %s\n\n", theory->detail);
}