//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Romeo and Juliet characters
typedef struct {
    char *name;
    int attractiveness;
    int wealth;
    int power;
} Character;

// Function to compare two characters
int compareCharacters(const void *a, const void *b) {
    const Character *charA = (const Character *)a;
    const Character *charB = (const Character *)b;

    // Sort by attractiveness, wealth, and power in descending order
    if (charA->attractiveness != charB->attractiveness) {
        return charB->attractiveness - charA->attractiveness;
    } else if (charA->wealth != charB->wealth) {
        return charB->wealth - charA->wealth;
    } else {
        return charB->power - charA->power;
    }
}

int main() {
    // Create a list of Romeo and Juliet characters
    Character characters[] = {
        {"Romeo", 10, 5, 5},
        {"Juliet", 10, 5, 5},
        {"Tybalt", 8, 7, 6},
        {"Mercutio", 7, 6, 5},
        {"Benvolio", 6, 4, 4},
        {"Paris", 9, 8, 3},
        {"Friar Laurence", 5, 3, 8},
        {"Nurse", 4, 2, 2},
    };
    const int numCharacters = sizeof(characters) / sizeof(Character);

    // Sort the characters
    qsort(characters, numCharacters, sizeof(Character), compareCharacters);

    // Assign Romeo and Juliet
    Character *romeo = &characters[0];
    Character *juliet = &characters[1];

    // Display the results
    printf("Romeo: %s\n", romeo->name);
    printf("Juliet: %s\n", juliet->name);

    return 0;
}