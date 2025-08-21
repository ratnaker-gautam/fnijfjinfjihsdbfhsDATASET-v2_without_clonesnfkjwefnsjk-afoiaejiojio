//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a struct to hold the conspiracy theory data
typedef struct {
    char *title;
    char *description;
    int year;
} conspiracy_theory;

// Define an array of possible conspiracy theory titles
char *titles[] = {
    "The Moon Landing was Faked",
    "9/11 was an Inside Job",
    "The JFK Assassination was a Cover-Up",
    "The Earth is Flat",
    "Aliens are Real"
};

// Define an array of possible conspiracy theory descriptions
char *descriptions[] = {
    "The evidence suggests that the Moon Landing was faked by the US government to win the space race against the Soviet Union.",
    "The 9/11 attacks were orchestrated by the US government to justify the invasion of Iraq and Afghanistan.",
    "The JFK Assassination was carried out by the CIA because he was planning to expose their involvement in the Bay of Pigs invasion.",
    "The Earth is actually flat, and all of the evidence to the contrary is a hoax perpetrated by NASA.",
    "Extraterrestrial life exists and has visited Earth in the past."
};

// Define an array of possible conspiracy theory years
int years[] = {
    1969,
    2001,
    1963,
    0,
    0
};

// Generate a random conspiracy theory
conspiracy_theory generate_conspiracy_theory() {
    // Get a random title
    int title_index = rand() % (sizeof(titles) / sizeof(char *));
    char *title = titles[title_index];

    // Get a random description
    int description_index = rand() % (sizeof(descriptions) / sizeof(char *));
    char *description = descriptions[description_index];

    // Get a random year
    int year_index = rand() % (sizeof(years) / sizeof(int));
    int year = years[year_index];

    // Create a new conspiracy theory
    conspiracy_theory theory;
    theory.title = title;
    theory.description = description;
    theory.year = year;

    return theory;
}

// Print a conspiracy theory
void print_conspiracy_theory(conspiracy_theory theory) {
    printf("Title: %s\n", theory.title);
    printf("Description: %s\n", theory.description);
    printf("Year: %d\n\n", theory.year);
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random conspiracy theory
    conspiracy_theory theory = generate_conspiracy_theory();

    // Print the conspiracy theory
    print_conspiracy_theory(theory);

    return 0;
}