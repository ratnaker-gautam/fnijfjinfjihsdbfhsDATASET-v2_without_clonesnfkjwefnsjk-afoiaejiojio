//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_FACTS 10
#define FACT_LENGTH 256

// Function to initialize the array of animal facts
void init_facts(char facts[MAX_FACTS][FACT_LENGTH]) {
    strcpy(facts[0], "An octopus has three hearts and blue blood.");
    strcpy(facts[1], "A group of flamingos is called a 'flamboyance'.");
    strcpy(facts[2], "Cows have best friends and get stressed when they are separated.");
    strcpy(facts[3], "A shrimp's heart is located in its head.");
    strcpy(facts[4], "Some cats are allergic to humans.");
    strcpy(facts[5], "A group of owls is known as a parliament.");
    strcpy(facts[6], "Sloths can hold their breath longer than dolphins can.");
    strcpy(facts[7], "Sea otters hold hands while sleeping to avoid drifting apart.");
    strcpy(facts[8], "Dolphins sleep with one eye open.");
    strcpy(facts[9], "A baby puffin is called a 'puffling'.");
}

// Function to get a random fact
const char* get_random_fact(char facts[MAX_FACTS][FACT_LENGTH]) {
    srand(time(NULL));
    int random_index = rand() % MAX_FACTS; // Random index selection
    return facts[random_index];
}

// Simulates a browser alert
void browser_alert(const char* fact) {
    char command[FACT_LENGTH + 50];
    snprintf(command, sizeof(command), "echo \"alert('%s');\" | xargs -I {} google-chrome --new-window --app=data:text/html,<!DOCTYPE html><html><body>{}</body></html>", fact);
    system(command);
}

int main() {
    char facts[MAX_FACTS][FACT_LENGTH];
    init_facts(facts);

    while (1) {
        const char* random_fact = get_random_fact(facts);
        printf("Displaying animal fact: %s\n", random_fact);
        browser_alert(random_fact);

        printf("Waiting for 10 seconds before the next fact...\n");
        sleep(10); // Delay for 10 seconds before the next fact
    }
    return 0;
}