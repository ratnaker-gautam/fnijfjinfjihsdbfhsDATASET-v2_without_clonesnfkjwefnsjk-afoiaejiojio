//Falcon2-11B DATASET v1.0 Category: Word Frequency Counter ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct {
    char* word;
    int count;
} Word;

int compareWords(const void* a, const void* b) {
    Word* w1 = (Word*)a;
    Word* w2 = (Word*)b;
    return strcmp(w1->word, w2->word);
}

int main() {
    int n;
    Word words[100];
    int i, j;
    char line[256];

    // Create an empty hash table
    for (i = 0; i < 100; i++) {
        words[i].word = NULL;
        words[i].count = 0;
    }

    // Prompt the user to enter words
    printf("Enter words (blank line to finish):\n");
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        // Trim leading/trailing whitespace
        line[strcspn(line, "\n\r")] = '\0';

        // Split the line into words
        char* word = strtok(line, " \n\r");
        while (word!= NULL) {
            // Increment the word's frequency
            for (j = 0; j < 100; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].count++;
                    break;
                }
            }

            // Add the word to the hash table if it doesn't exist
            if (words[j].word == NULL) {
                words[j].word = strdup(word);
                words[j].count = 1;
            }

            // Get the next word
            word = strtok(NULL, " \n\r");
        }
    }

    // Sort the words by frequency
    qsort(words, 100, sizeof(Word), compareWords);

    // Print the results
    printf("Word\tCount\n");
    for (i = 0; i < 100; i++) {
        if (words[i].word!= NULL) {
            printf("%s\t%d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}