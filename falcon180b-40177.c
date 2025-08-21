//Falcon-180B DATASET v1.0 Category: Data mining ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    struct WordFrequency *wordA = (struct WordFrequency *)a;
    struct WordFrequency *wordB = (struct WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char inputBuffer[1024];
    char *word;
    int wordLength;
    int i;
    int numWords = 0;
    struct WordFrequency words[MAX_WORDS];

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        inputBuffer[strcspn(inputBuffer, "\n")] = '\0'; // remove newline character

        word = strtok(inputBuffer, ",.?!;:\"'");
        while (word!= NULL) {
            wordLength = strlen(word);

            if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
                for (i = 0; i < numWords; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].frequency++;
                        break;
                    }
                }

                if (i == numWords) {
                    strncpy(words[numWords].word, word, MAX_WORD_LENGTH);
                    words[numWords].frequency = 1;
                    numWords++;

                    if (numWords == MAX_WORDS) {
                        printf("Warning: maximum number of words reached.\n");
                        break;
                    }
                }
            }

            word = strtok(NULL, ",.?!;:\"'");
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(struct WordFrequency), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}