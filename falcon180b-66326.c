//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    char sentence[1000];
    char word[MAX_WORD_LEN];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i, j;

    // Initialize all word counts to zero
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);

    // Convert the sentence to lowercase
    for (i = 0; i < strlen(sentence); i++) {
        sentence[i] = tolower(sentence[i]);
    }

    // Extract words from the sentence
    char *token = strtok(sentence, ",.?!;:");
    while (token!= NULL) {
        strcpy(word, token);

        // Remove punctuation from the end of the word
        int len = strlen(word);
        if (len > 0 && ispunct(word[len - 1])) {
            word[len - 1] = '\0';
        }

        // Check if the word is already in the list
        for (j = 0; j < numWords; j++) {
            if (strcmp(word, words[j].word) == 0) {
                words[j].count++;
                break;
            }
        }

        // If the word is not in the list, add it
        if (j == numWords) {
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
        }

        token = strtok(NULL, ",.?!;:");
    }

    // Print the word counts
    printf("Word counts:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}