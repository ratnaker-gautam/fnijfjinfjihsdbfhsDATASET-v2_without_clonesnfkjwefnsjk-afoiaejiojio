//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int wordsCount = 0;
    WordFrequency words[MAX_WORDS] = {0};

    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                strcpy(word, &line[i]);
                while (isalpha(line[i])) {
                    i++;
                    strcat(word, &line[i]);
                }
                i--;
                line[i] = '\0';

                int wordIndex = 0;
                while (wordIndex < wordsCount && strcmp(words[wordIndex].word, word)!= 0) {
                    wordIndex++;
                }

                if (wordIndex == wordsCount) {
                    strcpy(words[wordsCount].word, word);
                    words[wordsCount].frequency = 1;
                    wordsCount++;
                } else {
                    words[wordIndex].frequency++;
                }
            }
            i++;
        }
    }

    fclose(file);

    qsort(words, wordsCount, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < wordsCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}