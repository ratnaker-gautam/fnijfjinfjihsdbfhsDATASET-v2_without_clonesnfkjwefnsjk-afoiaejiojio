//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 100
#define MAX_LENGTH 256

// Struct to hold a conspiracy theory
typedef struct {
    char theory[MAX_LENGTH];
} ConspiracyTheory;

// Function to initialize conspiracy theories
void init_theories(ConspiracyTheory theories[]) {
    const char *base_theories[] = {
        "The moon landing was staged by Hollywood.",
        "Aliens are monitoring us through our smartphones.",
        "Birds are government drones used for surveillance.",
        "The Earth is flat and NASA is covering it up.",
        "Lizard people control the world from underground lairs.",
        "The COVID-19 vaccine contains microchips implanted by Bill Gates.",
        "Shakespeare never existed; his works were authored by a secret society.",
        "Global warming is a hoax created by scientists to gain funding.",
        "The pyramids were built by extraterrestrials.",
        "Bigfoot is an alien experiment gone wrong.",
        "The Titanic was sunk intentionally for insurance money.",
        "Elvis is alive and living in a secret bunker.",
        "The Bermuda Triangle is a portal to another dimension.",
        "Synthetic food is a trap set to control the population.",
        "Time travel is possible but is hidden from the public.",
        "Vaccines are used to control human behavior.",
        "Hollywood celebrities are all part of a cult.",
        "The internet is a government mind-control experiment.",
        "Every major world event has been orchestrated by a secret cabal.",
        "The toilet paper shortage was a distraction from a larger issue.",
        "Plastic is actually biodegradable, but it's being suppressed."
    };

    for (int i = 0; i < MAX_THEORIES; i++) {
        strcpy(theories[i].theory, base_theories[i % (sizeof(base_theories) / sizeof(base_theories[0]))]);
    }
}

// Function to generate a random conspiracy theory
void generate_random_theory(ConspiracyTheory theories[]) {
    srand(time(NULL)); // Seed the random number generator
    int index = rand() % MAX_THEORIES;
    printf("Random Conspiracy Theory: %s\n", theories[index].theory);
}

// Function to add a new conspiracy theory
void add_theory(ConspiracyTheory theories[], int *count) {
    if (*count >= MAX_THEORIES) {
        printf("Theory list is full, cannot add new theory.\n");
        return;
    }
    
    printf("Enter a new conspiracy theory (max %d characters): ", MAX_LENGTH - 1);
    getchar(); // To consume the newline from previous input
    fgets(theories[*count].theory, MAX_LENGTH, stdin);
    
    // Remove newline character
    theories[*count].theory[strcspn(theories[*count].theory, "\n")] = '\0';
    
    (*count)++;
    printf("Theory added successfully!\n");
}

// Function to display all conspiracy theories
void display_all_theories(ConspiracyTheory theories[], int count) {
    printf("\nAll Conspiracy Theories:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i + 1, theories[i].theory);
    }
}

int main() {
    ConspiracyTheory theories[MAX_THEORIES];
    int current_count = 10;  // Start with 10 theories initialized
    
    // Initialize theories
    init_theories(theories);
    
    int choice;
    do {
        printf("\nConspiracy Theory Generator:\n");
        printf("1. Generate random conspiracy theory\n");
        printf("2. Add a new conspiracy theory\n");
        printf("3. Display all conspiracy theories\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                generate_random_theory(theories);
                break;
            case 2:
                add_theory(theories, &current_count);
                break;
            case 3:
                display_all_theories(theories, current_count);
                break;
            case 4:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please choose again.\n");
        }
    } while (choice != 4);
    
    return 0;
}