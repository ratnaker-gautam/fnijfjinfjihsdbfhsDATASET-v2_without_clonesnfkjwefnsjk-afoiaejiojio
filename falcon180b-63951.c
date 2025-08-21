//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[1000];
    int num_words = 0;
    WordFrequency words[MAX_WORDS];

    // Read the file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Convert the line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        char* word = strtok(line, ",.!?;:\"'");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Exceeded maximum number of words.\n");
                fclose(file);
                return 1;
            }

            // Check if the word is already in the array
            bool found = false;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].frequency++;
                    found = true;
                    break;
                }
            }

            if (!found) {
                // Add the word to the array
                strcpy(words[num_words].word, word);
                words[num_words].frequency = 1;
                num_words++;
            }

            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    // Sort the array by frequency in descending order
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (words[j].frequency > words[i].frequency) {
                WordFrequency temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print the word frequency count
    printf("Word Frequency Count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    fclose(file);
    return 0;
}