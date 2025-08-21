//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 5000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char line[100];
    struct word words[MAX_WORDS];
    int num_words = 0;
    int i;

    // Open input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Read input file
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Split line into words
        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            // Check if word is already in hash table
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            // Add word to hash table if it's not already there
            if (i == num_words) {
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    // Close input file
    fclose(file);

    // Open output file
    file = fopen("output.txt", "w");
    if (file == NULL) {
        printf("Error: Could not open output file.\n");
        return 1;
    }

    // Write misspelled words to output file
    for (i = 0; i < num_words; i++) {
        if (words[i].count > 1) {
            fprintf(file, "%s: %d\n", words[i].word, words[i].count);
        }
    }

    // Close output file
    fclose(file);

    return 0;
}