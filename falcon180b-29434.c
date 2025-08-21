//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void* a, const void* b) {
    const struct WordFrequency* w1 = a;
    const struct WordFrequency* w2 = b;

    return strcmp(w1->word, w2->word);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[1024];
    char word[MAX_WORD_LENGTH];
    int wordLength = 0;
    struct WordFrequency words[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char* token = strtok(line, ",.!?;:\"'-");

        while (token!= NULL) {
            int i;
            for (i = 0; i < wordLength && token[i] == word[i]; i++) {
                // Do nothing
            }

            if (i == 0) {
                // New word
                strncpy(word, token, MAX_WORD_LENGTH);
                wordLength = strlen(word);
            } else {
                // Append to current word
                strncat(word, token, MAX_WORD_LENGTH - wordLength);
                wordLength += strlen(token) - 1;
            }

            token = strtok(NULL, ",.!?;:\"'-");
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(struct WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}