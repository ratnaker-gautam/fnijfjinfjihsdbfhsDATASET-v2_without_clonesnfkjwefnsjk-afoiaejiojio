//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the conspiracy theory types
#define TYPE_ALIEN 1
#define TYPE_GOVERNMENT 2
#define TYPE_MEDICAL 3
#define TYPE_OTHER 4

// Define the conspiracy theory sources
#define SOURCE_ANONYMOUS 1
#define SOURCE_EXPERT 2
#define SOURCE_WITNESS 3
#define SOURCE_DOCUMENT 4

// Define the conspiracy theory levels
#define LEVEL_LOW 1
#define LEVEL_MEDIUM 2
#define LEVEL_HIGH 3

// Generate a random number between min and max
int rand_range(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Generate a random conspiracy theory
void generate_conspiracy_theory(void) {
    // Get the current time
    time_t t = time(NULL);
    
    // Seed the random number generator
    srand(t);
    
    // Generate a random type
    int type = rand_range(TYPE_ALIEN, TYPE_OTHER);
    
    // Generate a random source
    int source = rand_range(SOURCE_ANONYMOUS, SOURCE_DOCUMENT);
    
    // Generate a random level
    int level = rand_range(LEVEL_LOW, LEVEL_HIGH);
    
    // Print the conspiracy theory
    printf("**Conspiracy Theory**\n");
    printf("Type: ");
    switch (type) {
        case TYPE_ALIEN:
            printf("Alien");
            break;
        case TYPE_GOVERNMENT:
            printf("Government");
            break;
        case TYPE_MEDICAL:
            printf("Medical");
            break;
        case TYPE_OTHER:
            printf("Other");
            break;
    }
    printf("\n");
    printf("Source: ");
    switch (source) {
        case SOURCE_ANONYMOUS:
            printf("Anonymous");
            break;
        case SOURCE_EXPERT:
            printf("Expert");
            break;
        case SOURCE_WITNESS:
            printf("Witness");
            break;
        case SOURCE_DOCUMENT:
            printf("Document");
            break;
    }
    printf("\n");
    printf("Level: ");
    switch (level) {
        case LEVEL_LOW:
            printf("Low");
            break;
        case LEVEL_MEDIUM:
            printf("Medium");
            break;
        case LEVEL_HIGH:
            printf("High");
            break;
    }
    printf("\n\n");
}

int main(void) {
    // Generate 10 random conspiracy theories
    for (int i = 0; i < 10; i++) {
        generate_conspiracy_theory();
    }
    
    return 0;
}