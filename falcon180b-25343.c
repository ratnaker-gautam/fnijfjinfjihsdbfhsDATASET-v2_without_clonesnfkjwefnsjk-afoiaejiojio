//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_SENTENCE_LEN 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *file;
    char sentence[MAX_SENTENCE_LEN];
    WordCount words[1000];
    int numWords = 0;
    int i;

    // Open the file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read in the sentences
    while (fgets(sentence, MAX_SENTENCE_LEN, file)!= NULL) {
        // Convert the sentence to lowercase
        for (i = 0; i < strlen(sentence); i++) {
            if (isalpha(sentence[i])) {
                sentence[i] = tolower(sentence[i]);
            }
        }

        // Tokenize the sentence
        char *token = strtok(sentence, ",.?!;:");
        while (token!= NULL) {
            // Ignore common words
            if (strcmp(token, "the")!= 0 &&
                strcmp(token, "a")!= 0 &&
                strcmp(token, "an")!= 0 &&
                strcmp(token, "and")!= 0 &&
                strcmp(token, "or")!= 0 &&
                strcmp(token, "but")!= 0) {
                // Add the word to the array
                if (numWords >= 1000) {
                    printf("Error: Too many words.\n");
                    exit(1);
                }
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Close the file
    fclose(file);

    // Sort the words
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print the word count
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}