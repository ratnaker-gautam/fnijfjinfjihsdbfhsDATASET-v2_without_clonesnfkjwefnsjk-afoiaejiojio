//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 20

typedef struct {
    char *word;
    int count;
} WordFrequency;

// Compares two words by their counts in descending order
int compareWords(const void *a, const void *b) {
    const WordFrequency *wa = (const WordFrequency *)a;
    const WordFrequency *wb = (const WordFrequency *)b;
    return wb->count - wa->count;
}

// Counts the frequency of words in a string
void countWords(char *str, WordFrequency *words) {
    char *token;
    char *rest = str;
    int i = 0;

    while ((token = strtok_r(rest, " ", &rest))) {
        bool found = false;

        for (int j = 0; j < i; j++) {
            if (strcmp(words[j].word, token) == 0) {
                words[j].count++;
                found = true;
                break;
            }
        }

        if (!found) {
            words[i].word = strdup(token);
            words[i].count = 1;
            i++;
        }
    }
}

// Checks if a string contains spammy words
bool isSpam(char *str, WordFrequency *spammyWords, int numSpammyWords) {
    char *token;
    char *rest = str;
    int i = 0;

    while ((token = strtok_r(rest, " ", &rest))) {
        for (int j = 0; j < numSpammyWords; j++) {
            if (strcmp(spammyWords[j].word, token) == 0) {
                return true;
            }
        }
    }

    return false;
}

// Loads a list of spammy words from a file
void loadSpammyWords(char *filename, WordFrequency *words, int *numWords) {
    FILE *fp = fopen(filename, "r");

    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    char line[MAX_WORD_LEN];

    while (fgets(line, MAX_WORD_LEN, fp)) {
        line[strcspn(line, "\n")] = 0; // Remove newline character
        words[*numWords].word = strdup(line);
        words[*numWords].count = 0;
        (*numWords)++;
    }

    fclose(fp);
}

int main() {
    WordFrequency words[MAX_WORDS];
    WordFrequency spammyWords[MAX_WORDS];
    char str[1000];
    int numWords = 0;
    int numSpammyWords = 0;

    loadSpammyWords("spammy-words.txt", spammyWords, &numSpammyWords);

    printf("Enter a string: ");
    fgets(str, 1000, stdin);

    countWords(str, words);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    printf("\nSpam detection result:\n");
    if (isSpam(str, spammyWords, numSpammyWords)) {
        printf("This string is spam.\n");
    } else {
        printf("This string is not spam.\n");
    }

    // Free the allocated memory
    for (int i = 0; i < numWords; i++) {
        free(words[i].word);
    }

    for (int i = 0; i < numSpammyWords; i++) {
        free(spammyWords[i].word);
    }

    return 0;
}