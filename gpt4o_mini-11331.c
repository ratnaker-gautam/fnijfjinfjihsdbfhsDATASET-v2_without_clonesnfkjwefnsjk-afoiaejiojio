//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// A hyper-digital city where data flows as neon lights in the streets
#define MAX_CYBERPUNK_HACKERS 100
#define HACKER_DATA_LEN 30

typedef struct {
    char name[HACKER_DATA_LEN];
    int skill_level;
    // Additional data can be added to enrich the hacker profile
} Hacker;

// Function declarations
void initHackers(Hacker *hackers, int count);
void displayHackers(Hacker *hackers, int count);
int binarySearch(Hacker *hackers, int left, int right, char *target);
void sortHackers(Hacker *hackers, int count);
void swap(Hacker *hacker1, Hacker *hacker2);
void intro();

int main() {
    srand(time(NULL));
    Hacker hackers[MAX_CYBERPUNK_HACKERS];
    int number_of_hackers = 10; // Adjust the number of hackers in the simulation
    char search_name[HACKER_DATA_LEN];
    
    intro(); // Cyberpunk world introduction
    
    initHackers(hackers, number_of_hackers);
    sortHackers(hackers, number_of_hackers);
    
    printf("\nList of Hackers in the Neon City:\n");
    displayHackers(hackers, number_of_hackers);
    
    printf("\nEnter Hacker's name to search: ");
    fgets(search_name, HACKER_DATA_LEN, stdin);
    
    // Remove newline character from the input
    search_name[strcspn(search_name, "\n")] = 0;
    
    int found_index = binarySearch(hackers, 0, number_of_hackers - 1, search_name);
    
    if (found_index != -1) {
        printf("Hacker found! %s | Skill Level: %d\n", 
               hackers[found_index].name, 
               hackers[found_index].skill_level);
    } else {
        printf("Hacker %s not found in the system.\n", search_name);
    }

    return 0;
}

// Welcome function to set the tone of the narrative
void intro() {
    printf("Welcome to Neon City, a sprawling metaverse of code and tech.\n");
    printf("The air pulses with data streams and nimble fingers.\n");
    printf("In the shadows, hackers in the dark alleys whisper names...\n");
}

// Function to initialize hacker data
void initHackers(Hacker *hackers, int count) {
    const char *names[] = {
        "RaiderX", "CypherZero", "PixelKnight", 
        "NeonGhost", "CodeNinja", "DataPhantom", 
        "ByteBandit", "QuantumGuru", "HackThePlanet", 
        "CyberSphinx"
    };
    
    for (int i = 0; i < count; i++) {
        strcpy(hackers[i].name, names[i % 10]);
        hackers[i].skill_level = rand() % 100 + 1; // Skill level is between 1 and 100
    }
}

// Function to display the list of hackers
void displayHackers(Hacker *hackers, int count) {
    for (int i = 0; i < count; i++) {
        printf("%d. %s | Skill Level: %d\n", 
               i + 1, 
               hackers[i].name, 
               hackers[i].skill_level);
    }
}

// Function to sort hackers by their name using Bubble Sort
void sortHackers(Hacker *hackers, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (strcmp(hackers[j].name, hackers[j + 1].name) > 0) {
                swap(&hackers[j], &hackers[j + 1]);
            }
        }
    }
}

// Function to swap two hackers
void swap(Hacker *hacker1, Hacker *hacker2) {
    Hacker temp = *hacker1;
    *hacker1 = *hacker2;
    *hacker2 = temp;
}

// Function to perform binary search on the sorted hackers array
int binarySearch(Hacker *hackers, int left, int right, char *target) {
    while (left <= right) {
        int mid = left + (right - left) / 2;

        // Compare middle element with target name
        int cmp = strcmp(hackers[mid].name, target);
        
        if (cmp == 0) {
            return mid; // Target found
        } else if (cmp < 0) {
            left = mid + 1; // Search in the right half
        } else {
            right = mid - 1; // Search in the left half
        }
    }
    return -1; // Target not found
}