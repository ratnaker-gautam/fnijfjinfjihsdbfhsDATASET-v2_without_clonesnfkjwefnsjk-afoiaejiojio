//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;

    if (wordA->frequency > wordB->frequency) {
        return -1;
    } else if (wordA->frequency < wordB->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    int lineNumber = 0;
    int totalWords = 0;
    WordFrequency words[MAX_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        lineNumber++;

        char *word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            totalWords++;

            int i;
            for (i = 0; i < MAX_WORDS && words[i].word[0]!= '\0'; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].frequency++;
                    break;
                }
            }

            if (i == MAX_WORDS) {
                if (totalWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    fclose(file);
                    return 1;
                }

                strncpy(words[totalWords].word, word, MAX_WORD_LENGTH - 1);
                words[totalWords].word[MAX_WORD_LENGTH - 1] = '\0';
                words[totalWords].frequency = 1;
                totalWords++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(words, totalWords, sizeof(WordFrequency), compareWords);

    printf("Word frequencies:\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}