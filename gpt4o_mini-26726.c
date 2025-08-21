//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 10000
#define MAX_SUGGESTIONS 5

// Function prototypes
void greetUser();
void loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH], int *wordCount);
void checkSpelling(const char *inputFile, char dictionary[][MAX_WORD_LENGTH], int wordCount);
int findWord(char *word, char dictionary[][MAX_WORD_LENGTH], int wordCount);
void suggestWords(char *incorrectWord, char dictionary[][MAX_WORD_LENGTH], int wordCount);

int main() {
    greetUser();

    char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int wordCount = 0;

    loadDictionary("dictionary.txt", dictionary, &wordCount);
    
    char inputFilename[MAX_WORD_LENGTH];
    printf("Please enter the name of the file you want to check: ");
    scanf("%s", inputFilename);

    checkSpelling(inputFilename, dictionary, wordCount);

    printf("\nThank you for using the cheerful spell checker! Happy writing!\n");
    return 0;
}

void greetUser() {
    printf("🌟 Welcome to the Cheerful Spell Checker! 🌟\n");
    printf("We’re here to brighten your day and make your writing sparkle!\n");
}

void loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH], int *wordCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Oh no! I couldn’t find the dictionary file. Please make sure it's named 'dictionary.txt'.\n");
        exit(EXIT_FAILURE);
    }

    while (fgets(dictionary[*wordCount], MAX_WORD_LENGTH, file) != NULL && *wordCount < MAX_DICTIONARY_SIZE) {
        dictionary[*wordCount][strcspn(dictionary[*wordCount], "\n")] = 0; // Remove newline character
        (*wordCount)++;
    }

    fclose(file);
    printf("🎉 Loaded %d words from the dictionary! 🎉\n", *wordCount);
}

void checkSpelling(const char *inputFile, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    FILE *file = fopen(inputFile, "r");
    if (!file) {
        printf("Oops! The file '%s' does not exist. Double-check the name and try again! 📁\n", inputFile);
        return;
    }

    char word[MAX_WORD_LENGTH];
    printf("📝 Let's check the spelling in the file '%s'.\n", inputFile);
    while (fscanf(file, "%s", word) != EOF) {
        // Clean the word by removing punctuation
        char cleanWord[MAX_WORD_LENGTH];
        int j = 0;
        for (int i = 0; word[i] != '\0'; i++) {
            if ((word[i] >= 'a' && word[i] <= 'z') || (word[i] >= 'A' && word[i] <= 'Z')) {
                cleanWord[j++] = word[i];
            }
        }
        cleanWord[j] = '\0'; // Null-terminate the cleaned word

        // Check if the word is in the dictionary
        if (findWord(cleanWord, dictionary, wordCount) == -1) {
            printf("😢 The word '%s' is misspelled!\n", cleanWord);
            suggestWords(cleanWord, dictionary, wordCount);
        }
    }

    fclose(file);
}

int findWord(char *word, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        if (strcasecmp(word, dictionary[i]) == 0) {
            return i; // Word found
        }
    }
    return -1; // Word not found
}

void suggestWords(char *incorrectWord, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    printf("Here are some suggestions for you:\n");
    int suggestionsCount = 0;

    // Suggest words that have the same starting letter
    for (int i = 0; i < wordCount && suggestionsCount < MAX_SUGGESTIONS; i++) {
        if (tolower(dictionary[i][0]) == tolower(incorrectWord[0])) {
            printf(" - %s\n", dictionary[i]);
            suggestionsCount++;
        }
    }

    if (suggestionsCount == 0) {
        printf("🤔 No suggestions found! Time to get creative!\n");
    }
}