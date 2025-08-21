//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_DIALOGUE_LENGTH 150

// Function prototypes
void printDialogue(const char* character, const char* dialogue);
void combineNames(const char* name1, const char* name2, char* combinedName);
void loveQuote(char* quote);

int main() {
    // Characters of the story
    char romeo[MAX_NAME_LENGTH] = "Romeo Montague";
    char juliet[MAX_NAME_LENGTH] = "Juliet Capulet";
    char combinedName[MAX_NAME_LENGTH * 2];
    
    // Dialogue strings
    char romeoDialogue[MAX_DIALOGUE_LENGTH];
    char julietDialogue[MAX_DIALOGUE_LENGTH];

    // Romeo expresses his love
    loveQuote(romeoDialogue);
    printDialogue(romeo, romeoDialogue);

    // Juliet responds with her affection
    snprintf(julietDialogue, sizeof(julietDialogue), "O Romeo, Romeo! wherefore art thou %s?", romeo);
    printDialogue(juliet, julietDialogue);
    
    // Combine their names
    combineNames(romeo, juliet, combinedName);
    printf("Together, they shall be known as: %s\n", combinedName);

    // Their love story continues
    snprintf(romeoDialogue, sizeof(romeoDialogue), "But, soft! what light through yonder window breaks?");
    printDialogue(romeo, romeoDialogue);

    snprintf(julietDialogue, sizeof(julietDialogue), "O, swear not by the moon, the inconstant moon.");
    printDialogue(juliet, julietDialogue);
    
    // Final love vowing
    printf("Thus, with a kiss, I die...\n");
    printf("So they sealed their fates, in tragedy entwined.\n");

    return 0;
}

// Function to print the character and their dialogue
void printDialogue(const char* character, const char* dialogue) {
    printf("%s: \"%s\"\n", character, dialogue);
}

// Function to combine two character names into one
void combineNames(const char* name1, const char* name2, char* combinedName) {
    snprintf(combinedName, MAX_NAME_LENGTH * 2, "%s & %s", name1, name2);
}

// Function to generate a random love quote
void loveQuote(char* quote) {
    const char* quotes[] = {
        "With love's light, my love is built.",
        "My heart is set on the fair Juliet.",
        "True love never dies.",
        "Parting is such sweet sorrow."
    };
    int randomIndex = rand() % 4; // Random index to pick a quote
    snprintf(quote, MAX_DIALOGUE_LENGTH, "%s", quotes[randomIndex]);
}