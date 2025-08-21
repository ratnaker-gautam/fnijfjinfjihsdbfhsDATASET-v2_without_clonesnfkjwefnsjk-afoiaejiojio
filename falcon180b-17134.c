//Falcon-180B DATASET v1.0 Category: Educational ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*)a;
    const WordCount* wordB = (const WordCount*)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE* file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int wordIndex = 0;
        char* token;

        // Tokenize the line into words
        token = strtok(line, " ");
        while (token!= NULL) {
            // Convert the word to lowercase
            for (i = 0; i < strlen(token); i++) {
                if (isalpha(token[i])) {
                    token[i] = tolower(token[i]);
                }
            }

            // Check if the word is already in the array
            int found = 0;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // If the word is not found, add it to the array
            if (!found) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;

                if (numWords >= MAX_WORDS) {
                    printf("Error: too many unique words in the file.\n");
                    fclose(file);
                    return 1;
                }
            }

            token = strtok(NULL, " ");
            wordIndex++;
        }
    }

    fclose(file);

    // Sort the words alphabetically
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print the word count for each unique word
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}