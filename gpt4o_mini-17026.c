//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Declarations of noble structures
typedef struct {
    char name[50];
    int strength;
} WiFiNetwork;

// Functions to be used in our quest
void summon_networks(WiFiNetwork networks[], int *count);
void display_networks(const WiFiNetwork networks[], int count);
void journey_for_strength(WiFiNetwork networks[], int count);
void sort_networks(WiFiNetwork networks[], int count);

int main() {
    WiFiNetwork networks[100]; // Storage for the noble networks
    int count = 0;
    
    printf("Hark! Welcome to the Wi-Fi Signal Strength Analyzer of yore!\n");
    printf("Gathering the noble networks from the ethereal realms...\n");
    
    summon_networks(networks, &count);
    sort_networks(networks, count); // Sort the networks by strength
    display_networks(networks, count); // Display the results
    
    return 0; // The end of our journey
}

// Function to summon the noble networks
void summon_networks(WiFiNetwork networks[], int *count) {
    *count = 0; // Reset the count for the quest
    
    // This is where we invoke the great command to detect networks (akin to a spell)
    FILE *fp;
    char command[] = "nmcli dev wifi"; // The great spell to summon networks
    char result[256];

    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Unable to summon the networks, brave knight!");
        return;
    }

    // We shall read results from the magic scroll
    while (fgets(result, sizeof(result), fp) != NULL && *count < 100) {
        if (*count == 0) {
            // Skipping the header
            continue;
        }
        sscanf(result, "%*s %*s %*s %d %[^\n]", &networks[*count].strength, networks[*count].name);
        (*count)++;
    }
    pclose(fp);
}

// Function to display the networks and their strength
void display_networks(const WiFiNetwork networks[], int count) {
    printf("\nBehold the noble networks and their strengths:\n");
    for (int i = 0; i < count; i++) {
        printf("Network: %s, Strength: %d\n", networks[i].name, networks[i].strength);
    }
}

// Function to sort networks based on strength
void sort_networks(WiFiNetwork networks[], int count) {
    // A valiant sorting algorithm - Bubble Sort
    for (int i = 0; i < count-1; i++) {
        for (int j = 0; j < count-i-1; j++) {
            if (networks[j].strength < networks[j+1].strength) {
                // Swapping knights in the list of networks
                WiFiNetwork temp = networks[j];
                networks[j] = networks[j+1];
                networks[j+1] = temp;
            }
        }
    }
}