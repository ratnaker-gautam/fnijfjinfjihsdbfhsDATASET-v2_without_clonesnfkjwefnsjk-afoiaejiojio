//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *word1 = (WordCount *)a;
    WordCount *word2 = (WordCount *)b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *file;
    char line[1000];
    char *word;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.?!;:\"'");
        while (word!= NULL) {
            // Convert word to lowercase
            for (i = 0; i < strlen(word); i++) {
                if (isalpha(word[i])) {
                    word[i] = tolower(word[i]);
                }
            }

            // Check if word is already in array
            int found = 0;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            if (!found) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                }

                strncpy(words[numWords].word, word, MAX_WORD_LENGTH);
                words[numWords].count = 1;
                numWords++;
            }

            word = strtok(NULL, ",.?!;:\"'");
        }
    }

    fclose(file);

    // Sort words alphabetically
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print word frequency
    printf("Word\tCount\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}