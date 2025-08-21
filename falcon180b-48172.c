//Falcon-180B DATASET v1.0 Category: Text processing ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int num_words = 0;
    int i, j;

    // Open input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read file line by line
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        // Tokenize line into words
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            // Check if word already exists in array
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    // Increment count for existing word
                    words[i].count++;
                    break;
                }
            }
            // Add new word to array if it doesn't exist
            if (i == num_words) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    // Sort words by count in descending order
    for (i = 0; i < num_words - 1; i++) {
        for (j = i + 1; j < num_words; j++) {
            if (words[j].count > words[i].count) {
                // Swap words and counts
                WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print word count
    printf("Word Count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(file);

    return 0;
}