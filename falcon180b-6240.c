//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE *input_file;
    char line[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int num_words = 0;
    int i;

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read input file line by line
    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        // Tokenize line into words
        char *token = strtok(line, " ");
        while (token!= NULL) {
            // Check if word is already in words array
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    // Increment count of existing word
                    words[i].count++;
                    break;
                }
            }
            // Add new word to words array
            if (i == num_words) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " ");
        }
    }

    // Close input file
    fclose(input_file);

    // Sort words array by count
    for (i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (words[j].count > words[i].count) {
                Word temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print word frequency table
    printf("Word\tFrequency\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    // Free memory
    for (i = 0; i < num_words; i++) {
        free(words[i].word);
    }
    free(words);

    return 0;
}