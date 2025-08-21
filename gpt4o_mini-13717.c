//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void init_word_frequencies(WordFrequency *wordFreqArray) {
    for (int i = 0; i < MAX_WORDS; i++) {
        wordFreqArray[i].count = 0;
    }
}

int find_word(WordFrequency *wordFreqArray, const char *word, int numWords) {
    for (int i = 0; i < numWords; i++) {
        if (strcmp(wordFreqArray[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int main() {
    FILE *file;
    char filename[50];
    char word[MAX_WORD_LENGTH];
    WordFrequency wordFreqArray[MAX_WORDS];
    int numWords = 0;

    printf("Enter the filename to read from: ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0; // Remove trailing newline

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    init_word_frequencies(wordFreqArray);

    while (fscanf(file, "%s", word) != EOF) {
        to_lowercase(word);

        // Remove punctuation from the word
        char cleaned_word[MAX_WORD_LENGTH];
        int j = 0;
        for (int i = 0; word[i]; i++) {
            if (isalpha(word[i]) || word[i] == '-') {
                cleaned_word[j++] = word[i];
            }
        }
        cleaned_word[j] = '\0';

        if (strlen(cleaned_word) > 0) {
            int index = find_word(wordFreqArray, cleaned_word, numWords);
            if (index == -1) {
                strncpy(wordFreqArray[numWords].word, cleaned_word, MAX_WORD_LENGTH);
                wordFreqArray[numWords].count = 1;
                numWords++;
            } else {
                wordFreqArray[index].count++;
            }
        }
    }

    fclose(file);

    printf("\nWord Frequency Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFreqArray[i].word, wordFreqArray[i].count);
    }

    return 0;
}