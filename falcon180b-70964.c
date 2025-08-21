//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compareWords(const void *a, const void *b) {
    const struct Word *wordA = a;
    const struct Word *wordB = b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    struct Word words[MAX_WORDS];
    int numWords = 0;

    // Open file for reading
    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    // Read file line by line
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        // Remove newline character from end of line
        line[strcspn(line, "\n")] = '\0';

        // Convert line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize line into words
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            // Check if word is already in array
            int found = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    // Increment count of existing word
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            // Add new word to array if not already present
            if (!found) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    // Sort words alphabetically
    qsort(words, numWords, sizeof(struct Word), compareWords);

    // Print word count
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close file
    fclose(file);

    return 0;
}