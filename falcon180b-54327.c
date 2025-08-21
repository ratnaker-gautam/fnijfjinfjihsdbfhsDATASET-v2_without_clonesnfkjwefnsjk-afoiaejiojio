//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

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
    char line[100];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    int i = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    struct WordFrequency words[MAX_WORDS];

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        line[strcspn(line, "\n")] = '\0';

        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            wordLength = strlen(token);

            if (wordLength > MAX_WORD_LENGTH) {
                wordLength = MAX_WORD_LENGTH;
            }

            strncpy(word, token, wordLength);
            word[wordLength] = '\0';

            for (int j = 0; j < i; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].frequency++;
                    break;
                }
            }

            if (i >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            strcpy(words[i].word, word);
            words[i].frequency = 1;
            i++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    qsort(words, i, sizeof(struct WordFrequency), compareWords);

    printf("Word\tFrequency\n");

    for (int j = 0; j < i; j++) {
        printf("%s\t%d\n", words[j].word, words[j].frequency);
    }

    fclose(inputFile);

    return 0;
}