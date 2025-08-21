//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void* a, const void* b) {
    const struct WordFrequency* wordA = (const struct WordFrequency*)a;
    const struct WordFrequency* wordB = (const struct WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(struct WordFrequency* wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(struct WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    FILE* file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    struct WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char* word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            int wordLength = strlen(word);

            if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
                int frequency = 1;

                for (int i = 0; i < numWords; i++) {
                    if (strcmp(wordFrequencies[i].word, word) == 0) {
                        frequency = wordFrequencies[i].frequency + 1;
                        break;
                    }
                }

                struct WordFrequency newWord = {.word = strdup(word),.frequency = frequency };

                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    break;
                }

                wordFrequencies[numWords++] = newWord;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    printWordFrequencies(wordFrequencies, numWords);

    fclose(file);

    return 0;
}