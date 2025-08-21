//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THEORIES 100

// Define the structure for a theory
typedef struct {
    char* name;
    char* description;
    int evidence;
    int popularity;
} Theory;

// Function prototypes
void generate_theory(Theory* theory);
int compare_theories(const void* a, const void* b);
void print_theory(const Theory* theory);

int main(void) {
    srand(time(NULL));

    // Initialize the array of theories
    Theory theories[MAX_THEORIES];

    // Populate the array with random theories
    for (int i = 0; i < MAX_THEORIES; i++) {
        generate_theory(&theories[i]);
    }

    // Sort the array by popularity
    qsort(theories, MAX_THEORIES, sizeof(Theory), compare_theories);

    // Print the top 10 most popular theories
    printf("Top 10 Most Popular Theories:\n");
    for (int i = 0; i < 10 && i < MAX_THEORIES; i++) {
        print_theory(&theories[i]);
    }

    return 0;
}

void generate_theory(Theory* theory) {
    theory->name = (char*) malloc(20 * sizeof(char));
    theory->description = (char*) malloc(100 * sizeof(char));
    theory->evidence = rand() % 100;
    theory->popularity = rand() % 100;

    sprintf(theory->name, "Theory %d", theory->evidence);
    sprintf(theory->description, "A theory with %d%% evidence and %d%% popularity.", theory->evidence, theory->popularity);
}

int compare_theories(const void* a, const void* b) {
    const Theory* theoryA = (const Theory*) a;
    const Theory* theoryB = (const Theory*) b;

    if (theoryA->popularity > theoryB->popularity) {
        return -1;
    } else if (theoryA->popularity < theoryB->popularity) {
        return 1;
    } else {
        return 0;
    }
}

void print_theory(const Theory* theory) {
    printf("%-20s %-80s\n", theory->name, theory->description);
}