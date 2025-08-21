//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LENGTH 256

// Function to generate a random number in a given range
int random_in_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to select a random element from an array
char* random_element(char* array[], int size) {
    return array[random_in_range(0, size - 1)];
}

// Function to generate a random conspiracy theory
void generate_conspiracy_theory(char* theme, char* group, char* event, char* method) {
    char *themes[] = {
        "The Moon Landing",
        "5G Technology",
        "Vaccines",
        "The Flat Earth Theory",
        "Weather Control"
    };
    
    char *groups[] = {
        "Illuminati",
        "Aliens",
        "Government Officials",
        "Big Business",
        "The Elite"
    };

    char *events[] = {
        "is a hoax.",
        "is used to control the population.",
        "exists to distract us.",
        "is a cover-up for Alien interactions.",
        "is engineered to increase their power."
    };

    char *methods[] = {
        "by manipulating media.",
        "through secret experiments.",
        "using subliminal messaging.",
        "by creating false narratives.",
        "via mind control technology."
    };

    // Generate conspiracy theory
    strcpy(theme, random_element(themes, sizeof(themes) / sizeof(themes[0])));
    strcpy(group, random_element(groups, sizeof(groups) / sizeof(groups[0])));
    strcpy(event, random_element(events, sizeof(events) / sizeof(events[0])));
    strcpy(method, random_element(methods, sizeof(methods) / sizeof(methods[0])));
}

// Main function
int main() {
    srand(time(NULL));

    char theme[MAX_LENGTH];
    char group[MAX_LENGTH];
    char event[MAX_LENGTH];
    char method[MAX_LENGTH];

    // Print header
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("=============================================\n");
    
    for (int i = 0; i < 5; i++) {
        // Generate conspiracy theory
        generate_conspiracy_theory(theme, group, event, method);
        
        // Output the generated conspiracy theory
        printf("Conspiracy Theory #%d:\n", i + 1);
        printf("\"%s %s %s %s\"\n", theme, group, event, method);
        printf("---------------------------------------------\n");
    }

    printf("Thank you for using the Random Conspiracy Theory Generator!\n");
    
    return 0;
}