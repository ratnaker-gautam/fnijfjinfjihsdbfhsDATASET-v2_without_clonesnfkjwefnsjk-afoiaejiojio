//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    struct WordFrequency *wordA = (struct WordFrequency *)a;
    struct WordFrequency *wordB = (struct WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

void printFrequencies(struct WordFrequency *frequencies, int count) {
    printf("Word Frequency:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].frequency);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH + 1];
    struct WordFrequency frequencies[MAX_WORDS];
    int count = 0;

    // Open the input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Read the file line by line
    while (fgets(line, MAX_WORD_LENGTH + 1, file)!= NULL) {
        // Convert the line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Split the line into words
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            // Check if the word is already in the frequency array
            int found = 0;
            for (int i = 0; i < count; i++) {
                if (strcmp(frequencies[i].word, word) == 0) {
                    frequencies[i].frequency++;
                    found = 1;
                    break;
                }
            }

            // If the word is not found, add it to the frequency array
            if (!found) {
                strncpy(frequencies[count].word, word, MAX_WORD_LENGTH);
                frequencies[count].word[MAX_WORD_LENGTH - 1] = '\0';
                frequencies[count].frequency = 1;
                count++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    // Sort the frequency array in alphabetical order
    qsort(frequencies, count, sizeof(struct WordFrequency), compareWords);

    // Print the word frequencies
    printFrequencies(frequencies, count);

    // Close the input file
    fclose(file);

    return 0;
}