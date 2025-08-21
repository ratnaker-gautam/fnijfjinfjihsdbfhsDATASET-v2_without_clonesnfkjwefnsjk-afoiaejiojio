//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *) a;
    WordCount *wordB = (WordCount *) b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[1000];
    char *token;
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;

    // Open the file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Tokenize the line
        token = strtok(line, " \t\n\r\f\v.,;:?!()[]{}<>");
        while (token!= NULL) {
            // Convert the token to lowercase
            char *lowerCaseToken = malloc(strlen(token) + 1);
            strcpy(lowerCaseToken, token);
            for (int i = 0; i < strlen(lowerCaseToken); i++) {
                lowerCaseToken[i] = tolower(lowerCaseToken[i]);
            }

            // Check if the word is already in the array
            WordCount *word = bsearch(&lowerCaseToken, words, numWords, sizeof(WordCount), compareWords);
            if (word == NULL) {
                // Add the word to the array
                if (numWords >= MAX_NUM_WORDS) {
                    printf("Error: too many words!\n");
                    exit(1);
                }
                strcpy(word->word, lowerCaseToken);
                word->count = 1;
                numWords++;
            } else {
                // Increment the count for the word
                word->count++;
            }

            // Get the next token
            token = strtok(NULL, " \t\n\r\f\v.,;:?!()[]{}<>");
        }
    }

    // Sort the array by word count
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print the word count for each word
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the file
    fclose(file);

    return 0;
}