//Falcon-180B DATASET v1.0 Category: Text processing ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int freq;
} WordFreq;

int main() {
    FILE *fp;
    char line[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    WordFreq words[MAX_WORDS];
    int num_words = 0;
    int i;

    // Open input file
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    // Read input file line by line
    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Tokenize line into words
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Convert word to lowercase
            for (i = 0; i < strlen(token); i++) {
                token[i] = tolower(token[i]);
            }

            // Check if word is already in array
            int found = 0;
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].freq++;
                    found = 1;
                    break;
                }
            }

            // If word is not in array, add it
            if (!found) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: maximum number of words exceeded.\n");
                    return 1;
                }
                strcpy(words[num_words].word, token);
                words[num_words].freq = 1;
                num_words++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    // Sort words by frequency
    for (i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (words[j].freq > words[i].freq) {
                WordFreq temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print word frequency table
    printf("Word\tFrequency\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].freq);
    }

    // Close input file
    fclose(fp);

    return 0;
}