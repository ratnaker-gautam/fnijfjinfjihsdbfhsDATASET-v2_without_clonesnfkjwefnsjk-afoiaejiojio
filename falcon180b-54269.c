//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[MAX_WORD_LEN];
    WordCount words[MAX_WORDS];
    int numWords = 0;

    // Open file for reading
    file = fopen("romeo_and_juliet.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read each line and count the frequency of words
    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        int wordLen;
        char *word;

        // Convert line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize line into words
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            wordLen = strlen(word);
            if (wordLen > MAX_WORD_LEN) {
                wordLen = MAX_WORD_LEN;
            }
            strncpy(words[numWords].word, word, wordLen);
            words[numWords].count = 1;
            numWords++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    // Sort words by frequency
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print top 10 most frequent words
    printf("Top 10 most frequent words:\n");
    for (int i = 0; i < 10 && i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close file
    fclose(file);

    return 0;
}