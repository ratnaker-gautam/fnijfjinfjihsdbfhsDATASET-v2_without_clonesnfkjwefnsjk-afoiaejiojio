//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        int wordLength = 0;
        char *token = strtok(line, " \t\n\r\f\v,.!?;:\"'");
        while (token!= NULL) {
            int len = strlen(token);
            if (len > MAX_WORD_LENGTH) {
                len = MAX_WORD_LENGTH;
            }
            strncpy(word, token, len);
            word[len] = '\0';
            for (i = 0; i < len; i++) {
                word[i] = tolower(word[i]);
            }
            WordFrequency *foundWord = bsearch(word, words, numWords, sizeof(WordFrequency), compareWords);
            if (foundWord == NULL) {
                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    exit(1);
                }
                strcpy(foundWord->word, word);
                foundWord->frequency = 1;
                numWords++;
            } else {
                foundWord->frequency++;
            }
            token = strtok(NULL, " \t\n\r\f\v,.!?;:\"'");
        }
    }

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\t\tFrequency\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}