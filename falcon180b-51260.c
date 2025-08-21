//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_TOKENS 1000000

typedef struct {
    char* word;
    int count;
} WordCount;

int compare(const void* a, const void* b) {
    WordCount* wc1 = (WordCount*)a;
    WordCount* wc2 = (WordCount*)b;
    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char** argv) {
    FILE* fp;
    char line[1024];
    char* token;
    WordCount* words = (WordCount*)malloc(MAX_TOKENS * sizeof(WordCount));
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " \t\n\r\f\v.,!?;:\"'");
        while (token!= NULL) {
            // Convert to lowercase
            for (int i = 0; i < strlen(token); i++) {
                token[i] = tolower(token[i]);
            }

            // Check if word already exists in hash table
            WordCount* wc = bsearch(token, words, numWords, sizeof(WordCount), compare);
            if (wc!= NULL) {
                wc->count++;
            } else {
                // Add new word to hash table
                wc = (WordCount*)realloc(words, (numWords + 1) * sizeof(WordCount));
                wc[numWords].word = strdup(token);
                wc[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, " \t\n\r\f\v.,!?;:\"'");
        }
    }

    fclose(fp);

    // Sort words by count
    qsort(words, numWords, sizeof(WordCount), compare);

    // Print word count
    printf("Word Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Free memory
    for (int i = 0; i < numWords; i++) {
        free(words[i].word);
    }
    free(words);

    return 0;
}