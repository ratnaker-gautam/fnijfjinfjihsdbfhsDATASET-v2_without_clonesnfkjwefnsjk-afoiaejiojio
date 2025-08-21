//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define a structure to hold spammy words
typedef struct SpammyWord {
    char* word;
    int count;
} SpammyWord;

// Define a function to compare two SpammyWords by count
int compareSpammyWords(const void* a, const void* b) {
    const SpammyWord* wa = (const SpammyWord*)a;
    const SpammyWord* wb = (const SpammyWord*)b;
    return wb->count - wa->count;
}

// Define a function to count the occurrences of a word in a string
int countWordOccurrences(const char* str, const char* word) {
    int count = 0;
    int len = strlen(word);
    for (int i = 0; i < strlen(str) - len + 1; i++) {
        if (strncmp(str + i, word, len) == 0) {
            count++;
        }
    }
    return count;
}

// Define a function to check if a string contains any spammy words
int containsSpammyWords(const char* str, const SpammyWord* spammyWords, int numSpammyWords) {
    for (int i = 0; i < numSpammyWords; i++) {
        if (countWordOccurrences(str, spammyWords[i].word) > 0) {
            return 1;
        }
    }
    return 0;
}

// Define a function to load spammy words from a file
int loadSpammyWords(const char* filename, SpammyWord** spammyWords) {
    // Open the file
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }

    // Count the number of lines in the file
    int numLines = 0;
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        numLines++;
    }

    // Allocate memory for the spammy words
    *spammyWords = (SpammyWord*)malloc(sizeof(SpammyWord) * numLines);

    // Read the lines from the file and store them in the spammy words array
    int i = 0;
    rewind(file);
    while (fgets(line, sizeof(line), file)) {
        // Remove the newline character from the line
        line[strlen(line) - 1] = '\0';
        
        // Allocate memory for the word
        (*spammyWords)[i].word = (char*)malloc(strlen(line) + 1);

        // Copy the word into the array
        strcpy((*spammyWords)[i].word, line);

        // Initialize the count to 0
        (*spammyWords)[i].count = 0;

        i++;
    }

    // Close the file
    fclose(file);

    return numLines;
}

// Define a function to free the memory allocated for the spammy words
void freeSpammyWords(SpammyWord* spammyWords, int numSpammyWords) {
    for (int i = 0; i < numSpammyWords; i++) {
        free(spammyWords[i].word);
    }
    free(spammyWords);
}

// Define a function to test the spam detection system
void testSpamDetectionSystem(const char* filename, const char* spammyWordsFilename) {
    // Load the spammy words from the file
    SpammyWord* spammyWords;
    int numSpammyWords = loadSpammyWords(spammyWordsFilename, &spammyWords);
    if (numSpammyWords == -1) {
        printf("Error loading spammy words from file.\n");
        return;
    }

    // Open the file containing the messages
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    // Read the lines from the file and check for spammy words
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Remove the newline character from the line
        line[strlen(line) - 1] = '\0';

        // Convert the line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Check for spammy words
        if (containsSpammyWords(line, spammyWords, numSpammyWords)) {
            printf("Spam: %s\n", line);
        }
    }

    // Close the file
    fclose(file);

    // Free the memory allocated for the spammy words
    freeSpammyWords(spammyWords, numSpammyWords);
}

// Define the main function
int main() {
    // Test the spam detection system
    testSpamDetectionSystem("messages.txt", "spammyWords.txt");

    return 0;
}