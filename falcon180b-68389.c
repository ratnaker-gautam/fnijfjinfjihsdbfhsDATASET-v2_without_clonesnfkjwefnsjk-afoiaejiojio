//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_NUM_WORDS 1000

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    struct Word words[MAX_NUM_WORDS];
    int num_words = 0;
    int i, j;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s.\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *token;
        int word_length;

        line[strcspn(line, "\n")] = '\0'; // Remove newline character

        // Tokenize line into words
        token = strtok(line, ",.!?;:\"'-");
        while (token!= NULL) {
            // Convert word to lowercase
            word_length = strlen(token);
            for (i = 0; i < word_length; i++) {
                token[i] = tolower(token[i]);
            }

            // Check if word is already in array
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    // Word exists, increment count
                    words[i].count++;
                    break;
                }
            }

            // Word not found, add to array
            if (i == num_words) {
                strncpy(words[num_words].word, token, MAX_WORD_LENGTH);
                words[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, ",.!?;:\"'-");
        }
    }

    fclose(fp);

    // Print word count
    printf("Word Count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}