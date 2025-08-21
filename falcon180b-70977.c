//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *) a;
    WordCount *wordB = (WordCount *) b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[1000];
    char word[MAX_WORD_LEN];
    WordCount words[MAX_WORDS] = { 0 };
    int numWords = 0;
    int i;

    // Read input from user
    printf("Enter thy text: ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Convert input to lowercase
    for (i = 0; input[i]!= '\0'; i++) {
        input[i] = tolower(input[i]);
    }

    // Split input into words
    char *token = strtok(input, ",.!?;:");
    while (token!= NULL) {
        // Check if word is already in array
        int found = 0;
        for (i = 0; i < numWords; i++) {
            if (strcmp(words[i].word, token) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }
        // Add new word to array
        if (!found) {
            strncpy(words[numWords].word, token, MAX_WORD_LEN);
            words[numWords].word[MAX_WORD_LEN - 1] = '\0';
            words[numWords].count = 1;
            numWords++;
        }
        token = strtok(NULL, ",.!?;:");
    }

    // Sort words alphabetically
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print word count
    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}