//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct {
    char *word;
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    WordCount *w1 = (WordCount *)a;
    WordCount *w2 = (WordCount *)b;
    return strcmp(w1->word, w2->word);
}

int main() {
    srand(time(NULL));

    // Initialize the dictionary
    int dictionarySize = 10000;
    WordCount dictionary[dictionarySize];
    for (int i = 0; i < dictionarySize; i++) {
        dictionary[i].word = NULL;
        dictionary[i].count = 0;
    }

    // Load the dictionary
    FILE *f = fopen("dictionary.txt", "r");
    if (f == NULL) {
        perror("Error opening dictionary file");
        return 1;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), f)) {
        char *word = malloc(strlen(buffer) + 1);
        strcpy(word, buffer);
        word[strlen(word) - 1] = '\0';

        int index = rand() % dictionarySize;
        if (dictionary[index].word == NULL) {
            dictionary[index].word = word;
            dictionary[index].count = 1;
        } else {
            free(word);
        }
    }

    fclose(f);

    // Initialize the spam filter
    int spamFilterSize = 1000;
    WordCount spamFilter[spamFilterSize];
    for (int i = 0; i < spamFilterSize; i++) {
        spamFilter[i].word = NULL;
        spamFilter[i].count = 0;
    }

    // Load the spam filter
    f = fopen("spamfilter.txt", "r");
    if (f == NULL) {
        perror("Error opening spam filter file");
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), f)) {
        char *word = malloc(strlen(buffer) + 1);
        strcpy(word, buffer);
        word[strlen(word) - 1] = '\0';

        int index = rand() % spamFilterSize;
        if (spamFilter[index].word == NULL) {
            spamFilter[index].word = word;
            spamFilter[index].count = 1;
        } else {
            free(word);
        }
    }

    fclose(f);

    // Process the input
    char input[1024];
    while (fgets(input, sizeof(input), stdin)) {
        // Tokenize the input
        char *tokens[100];
        int tokenCount = 0;
        char *token = strtok(input, " ");
        while (token != NULL) {
            tokens[tokenCount++] = token;
            token = strtok(NULL, " ");
        }

        // Calculate the spam score
        int spamScore = 0;
        for (int i = 0; i < tokenCount; i++) {
            // Convert the token to lowercase
            for (int j = 0; j < strlen(tokens[i]); j++) {
                tokens[i][j] = tolower(tokens[i][j]);
            }

            // Check if the token is in the dictionary
            int index = bsearch(tokens[i], dictionary, dictionarySize, sizeof(WordCount), compare);
            if (index >= 0) {
                spamScore -= dictionary[index].count;
            }

            // Check if the token is in the spam filter
            index = bsearch(tokens[i], spamFilter, spamFilterSize, sizeof(WordCount), compare);
            if (index >= 0) {
                spamScore += spamFilter[index].count;
            }
        }

        // Print the spam score
        printf("Spam score: %d\n", spamScore);

        // Free the tokens
        for (int i = 0; i < tokenCount; i++) {
            free(tokens[i]);
        }
    }

    // Free the dictionary and spam filter
    for (int i = 0; i < dictionarySize; i++) {
        if (dictionary[i].word != NULL) {
            free(dictionary[i].word);
        }
    }

    for (int i = 0; i < spamFilterSize; i++) {
        if (spamFilter[i].word != NULL) {
            free(spamFilter[i].word);
        }
    }

    return 0;
}