//Falcon-180B DATASET v1.0 Category: Data mining ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

struct WordFrequency {
    char word[MAX_WORD_LEN];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    struct WordFrequency *wordA = (struct WordFrequency *)a;
    struct WordFrequency *wordB = (struct WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LEN];
    int wordCount = 0;
    struct WordFrequency words[MAX_WORDS];

    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            strcpy(word, token);
            int i;

            for (i = 0; i < wordCount; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].frequency++;
                    break;
                }
            }

            if (i == wordCount) {
                if (wordCount >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    break;
                }

                strcpy(words[wordCount].word, word);
                words[wordCount].frequency = 1;
                wordCount++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(words, wordCount, sizeof(struct WordFrequency), compareWords);

    printf("Word\tFrequency\n");

    for (int i = 0; i < wordCount; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}