//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_count_t;

int main(int argc, char *argv[]) {
    FILE *input_file;
    FILE *output_file;
    char line[MAX_WORD_LENGTH];
    word_count_t words[MAX_WORDS];
    int word_count = 0;
    int i, j;

    // Open input file for reading
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Open output file for writing
    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        exit(1);
    }

    // Read input file line by line
    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        // Split line into words
        char *word = strtok(line, ",.!?;:\"'");
        while (word!= NULL) {
            // Check if word is already in hash table
            for (i = 0; i < word_count; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    // Word already exists, increment count
                    words[i].count++;
                    break;
                }
            }
            // Word does not exist, add to hash table
            if (i == word_count) {
                strcpy(words[word_count].word, word);
                words[word_count].count = 1;
                word_count++;
            }
            // Get next word
            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    // Sort words by frequency
    for (i = 0; i < word_count - 1; i++) {
        for (j = i + 1; j < word_count; j++) {
            if (words[j].count > words[i].count) {
                // Swap words
                word_count_t temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Write output file
    for (i = 0; i < word_count; i++) {
        fprintf(output_file, "%s: %d\n", words[i].word, words[i].count);
    }

    // Close files
    fclose(input_file);
    fclose(output_file);

    return 0;
}