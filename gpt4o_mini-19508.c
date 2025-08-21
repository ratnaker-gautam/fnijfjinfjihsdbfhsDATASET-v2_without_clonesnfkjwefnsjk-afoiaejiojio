//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int compareWords(const void *a, const void *b) {
    WordCount *wordCountA = (WordCount *)a;
    WordCount *wordCountB = (WordCount *)b;
    return strcmp(wordCountA->word, wordCountB->word);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    WordCount words[MAX_WORDS];
    int wordIndex = 0;
    char buffer[MAX_WORD_LEN];
    
    while (fscanf(file, "%99s", buffer) == 1) {
        toLowerCase(buffer);
        int found = 0;

        // Check if the word is already in the list
        for (int i = 0; i < wordIndex; i++) {
            if (strcmp(words[i].word, buffer) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        // If the word was not found, add it to the list
        if (!found && wordIndex < MAX_WORDS) {
            strcpy(words[wordIndex].word, buffer);
            words[wordIndex].count = 1;
            wordIndex++;
        }
    }

    fclose(file);

    // Sort the words by alphabetical order
    qsort(words, wordIndex, sizeof(WordCount), compareWords);

    // Print out the words and their counts
    printf("Word Frequency:\n");
    for (int i = 0; i < wordIndex; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return EXIT_SUCCESS;
}