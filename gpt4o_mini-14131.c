//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_WORDS 10000

// Function to load the dictionary into an array
int loadDictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open the dictionary file.\n");
        return -1;
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline character
        dictionary[count][strcspn(dictionary[count], "\n")] = 0;
        count++;
        if (count >= MAX_DICTIONARY_WORDS) break; // Limit the number of words
    }

    fclose(file);
    return count; // Return number of words loaded
}

// Function to check if a word is in the dictionary
int isWordInDictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    for (int i = 0; i < dictSize; i++) {
        if (strcasecmp(word, dictionary[i]) == 0) { // Case-insensitive comparison
            return 1; // Found
        }
    }
    return 0; // Not found
}

// Function to calculate Levenshtein distance
int levenshteinDistance(const char *s1, const char *s2) {
    int len1 = strlen(s1), len2 = strlen(s2);
    int **d = malloc((len1 + 1) * sizeof(int *));
    
    for (int i = 0; i <= len1; i++) {
        d[i] = malloc((len2 + 1) * sizeof(int));
        d[i][0] = i;
    }
    
    for (int j = 0; j <= len2; j++) {
        d[0][j] = j;
    }

    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
            d[i][j] = fmin(fmin(d[i - 1][j] + 1, d[i][j - 1] + 1), d[i - 1][j - 1] + cost);
        }
    }

    int distance = d[len1][len2];
    
    for (int i = 0; i <= len1; i++) {
        free(d[i]);
    }
    free(d);
    return distance;
}

// Function to suggest words similar to a misspelled word
void suggestWords(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictSize) {
    int minDistance = 3; // Adjust as necessary for your use case
    printf("Suggestions for '%s':\n", word);
    for (int i = 0; i < dictSize; i++) {
        int dist = levenshteinDistance(word, dictionary[i]);
        if (dist < minDistance) {
            printf("  - %s (distance: %d)\n", dictionary[i], dist);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return 1;
    }

    char dictionary[MAX_DICTIONARY_WORDS][MAX_WORD_LENGTH];
    int dictSize = loadDictionary(argv[1], dictionary);
    if (dictSize < 0) return 1;

    FILE *textFile = fopen(argv[2], "r");
    if (!textFile) {
        fprintf(stderr, "Could not open the text file.\n");
        return 1;
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(textFile, "%s", word) == 1) {
        // Remove punctuation
        char cleanWord[MAX_WORD_LENGTH];
        int j = 0;
        for (int i = 0; word[i] != '\0'; i++) {
            if (isalpha(word[i]) || word[i] == '-') {
                cleanWord[j++] = tolower(word[i]);
            }
        }
        cleanWord[j] = '\0';

        if (!isWordInDictionary(cleanWord, dictionary, dictSize)) {
            printf("Misspelled word: '%s'\n", cleanWord);
            suggestWords(cleanWord, dictionary, dictSize);
        }
    }

    fclose(textFile);
    return 0;
}