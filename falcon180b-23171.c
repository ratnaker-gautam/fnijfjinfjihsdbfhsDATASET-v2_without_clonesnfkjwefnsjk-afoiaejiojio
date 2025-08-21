//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *w1 = a;
    const WordFrequency *w2 = b;
    return strcmp(w1->word, w2->word);
}

int main() {
    char line[1000];
    FILE *file;
    int wordCount = 0;
    WordFrequency words[MAX_WORDS];

    // Open file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            // Convert word to lowercase
            for (int i = 0; i < strlen(word); i++) {
                if (isalpha(word[i])) {
                    word[i] = tolower(word[i]);
                }
            }
            // Check if word is already in array
            int found = 0;
            for (int i = 0; i < wordCount; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            // Add new word to array if not found
            if (!found) {
                strncpy(words[wordCount].word, word, MAX_WORD_LENGTH);
                words[wordCount].count = 1;
                wordCount++;
            }
            // Get next word
            word = strtok(NULL, ",.!?;:");
        }
    }

    // Sort array by word frequency
    qsort(words, wordCount, sizeof(WordFrequency), compareWords);

    // Print word frequency
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close file
    fclose(file);
    return 0;
}