//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000

struct Word {
    char *word;
    int frequency;
};

int compareWords(const void *a, const void *b) {
    struct Word *wordA = (struct Word *) a;
    struct Word *wordB = (struct Word *) b;

    if (wordA->frequency > wordB->frequency)
        return -1;
    else if (wordA->frequency < wordB->frequency)
        return 1;
    else
        return 0;
}

int main() {
    FILE *file;
    char line[100];
    char *word;
    struct Word words[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.!?;:\"'");

        while (word!= NULL) {
            int i;

            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].frequency++;
                    break;
                }
            }

            if (i == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    exit(1);
                }

                words[numWords].word = strdup(word);
                words[numWords].frequency = 1;
                numWords++;
            }

            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(struct Word), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}