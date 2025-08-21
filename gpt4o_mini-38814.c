//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: light-weight
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_LENGTH 50

// Structure to hold English and Alien words
typedef struct {
    char english[MAX_LENGTH];
    char alien[MAX_LENGTH];
} WordPair;

// The translator dictionary
WordPair dictionary[MAX_WORDS];
int wordCount = 0;

// Function to initialize the dictionary
void initializeDictionary() {
    strcpy(dictionary[wordCount].english, "hello");
    strcpy(dictionary[wordCount++].alien, "zortan");

    strcpy(dictionary[wordCount].english, "world");
    strcpy(dictionary[wordCount++].alien, "garnok");

    strcpy(dictionary[wordCount].english, "friend");
    strcpy(dictionary[wordCount++].alien, "blorx");

    strcpy(dictionary[wordCount].english, "enemy");
    strcpy(dictionary[wordCount++].alien, "zqilth");

    strcpy(dictionary[wordCount].english, "food");
    strcpy(dictionary[wordCount++].alien, "vulk");

    strcpy(dictionary[wordCount].english, "water");
    strcpy(dictionary[wordCount++].alien, "trill");

    strcpy(dictionary[wordCount].english, "home");
    strcpy(dictionary[wordCount++].alien, "krath");

    strcpy(dictionary[wordCount].english, "peace");
    strcpy(dictionary[wordCount++].alien, "slox");

    strcpy(dictionary[wordCount].english, "war");
    strcpy(dictionary[wordCount++].alien, "frot");

    strcpy(dictionary[wordCount].english, "love");
    strcpy(dictionary[wordCount++].alien, "jixon");
}

// Function to translate English to Alien
void translateToAlien(char* englishWord) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(dictionary[i].english, englishWord) == 0) {
            printf("Alien translation of '%s': '%s'\n", englishWord, dictionary[i].alien);
            return;
        }
    }
    printf("No translation found for '%s'.\n", englishWord);
}

// Function to display the dictionary
void displayDictionary() {
    printf("Dictionary:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("English: %s -> Alien: %s\n", dictionary[i].english, dictionary[i].alien);
    }
}

int main() {
    char input[MAX_LENGTH];

    // Initialize the dictionary with English to Alien translations
    initializeDictionary();

    // Display the complete dictionary
    displayDictionary();

    // Run the translation loop
    printf("\nEnter an English word to translate to Alien (or type 'exit' to quit):\n");
    while (1) {
        printf("> ");
        scanf("%s", input);

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Farewell!\n");
            break;
        }

        translateToAlien(input);
    }

    return 0;
}