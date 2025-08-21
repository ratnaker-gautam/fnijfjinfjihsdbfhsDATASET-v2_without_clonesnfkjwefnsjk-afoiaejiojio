//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICT_WORDS 1000
#define MAX_MISSPELLINGS 100

// Shockingly, we're going to need a structure for our dictionary words
typedef struct {
    char word[MAX_WORD_LENGTH];
} DictionaryWord;

// The dictionary itself
DictionaryWord dictionary[MAX_DICT_WORDS];
int dictSize = 0;

// Function to load the dictionary
void loadDictionary(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Whoa! Can't open the dictionary file: %s\n", filename);
        exit(EXIT_FAILURE);
    }
    while (fgets(dictionary[dictSize].word, MAX_WORD_LENGTH, file) && dictSize < MAX_DICT_WORDS) {
        dictionary[dictSize].word[strcspn(dictionary[dictSize].word, "\n")] = 0; // Remove newline
        dictSize++;
    }
    fclose(file);
    printf("Dictionary loaded with %d words. Mind-blowing!\n", dictSize);
}

// Function to check if a word is in the dictionary
int isWordInDictionary(const char *word) {
    for (int i = 0; i < dictSize; i++) {
        if (strcasecmp(dictionary[i].word, word) == 0) {
            return 1; // Found the word! Amazingly shocking!
        }
    }
    return 0; // Word not found, what a catastrophe!
}

// Function to split a sentence into words
int splitIntoWords(const char *sentence, char words[MAX_MISSPELLINGS][MAX_WORD_LENGTH]) {
    int count = 0;
    const char *p = sentence;
    while (*p) {
        while (*p && !isalpha(*p)) p++; // skip non-alphabetic characters
        if (*p) {
            int len = 0;
            while (isalpha(*p) && len < MAX_WORD_LENGTH - 1) {
                words[count][len++] = *p++;
            }
            words[count][len] = '\0'; // Null-terminate the word
            count++;
        }
    }
    return count;
}

// Function to check the spelling of each word in a sentence
void checkSpelling(const char *sentence) {
    char words[MAX_MISSPELLINGS][MAX_WORD_LENGTH];
    int wordCount = splitIntoWords(sentence, words);
    
    printf("Checking the spelling of %d words... This could be shocking!\n", wordCount);
    // Loop through the words and check them
    for (int i = 0; i < wordCount; i++) {
        if (!isWordInDictionary(words[i])) {
            printf("Oh no! The word '%s' is misspelled!\n", words[i]);
        } else {
            printf("Word '%s' is spelled correctly. Phew!\n", words[i]);
        }
    }
}

int main() {
    char *fileName = "dictionary.txt";
    loadDictionary(fileName);

    // Get the sentence from user input
    char sentence[500];
    printf("Enter a sentence to check its spelling: ");
    fgets(sentence, sizeof(sentence), stdin);
    sentence[strcspn(sentence, "\n")] = 0; // Remove newline

    checkSpelling(sentence);

    return 0;
}