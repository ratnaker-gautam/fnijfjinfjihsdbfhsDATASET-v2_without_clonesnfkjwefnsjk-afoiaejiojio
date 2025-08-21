//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100
#define MIN_WORD_LEN 3

typedef struct {
    char *word;
    int count;
} WordCount;

typedef struct {
    WordCount *words;
    int numWords;
} WordList;

void initialize_word_list(WordList *wordList) {
    wordList->numWords = 0;
    wordList->words = NULL;
}

void add_word(WordList *wordList, char *word) {
    WordCount *wordCount = NULL;
    for (int i = 0; i < wordList->numWords; i++) {
        if (strcmp(wordList->words[i].word, word) == 0) {
            wordCount = &wordList->words[i];
            break;
        }
    }
    if (wordCount == NULL) {
        wordCount = (WordCount *) malloc(sizeof(WordCount));
        wordCount->word = strdup(word);
        wordCount->count = 1;
        wordList->numWords++;
        wordList->words = (WordCount *) realloc(wordList->words, wordList->numWords * sizeof(WordCount));
        wordList->words[wordList->numWords - 1] = *wordCount;
    } else {
        wordCount->count++;
    }
}

void print_word_list(WordList *wordList) {
    printf("Word Count:\n");
    for (int i = 0; i < wordList->numWords; i++) {
        printf("%s: %d\n", wordList->words[i].word, wordList->words[i].count);
    }
}

void tokenize(char *text, char **tokens) {
    int numTokens = 0;
    char *token = strtok(text, ",.?!;:");
    while (token!= NULL) {
        if (strlen(token) >= MIN_WORD_LEN) {
            tokens[numTokens] = strdup(token);
            numTokens++;
        }
        if (numTokens >= MAX_TOKENS) {
            break;
        }
        token = strtok(NULL, ",.?!;:");
    }
}

int is_spam(char *text) {
    WordList wordList;
    initialize_word_list(&wordList);
    char *tokens[MAX_TOKENS];
    int numTokens = 0;
    tokenize(text, tokens);
    for (int i = 0; i < numTokens; i++) {
        add_word(&wordList, tokens[i]);
    }
    if (wordList.numWords > 0) {
        WordCount *mostCommonWord = wordList.words;
        for (int i = 1; i < wordList.numWords; i++) {
            if (mostCommonWord->count < wordList.words[i].count) {
                mostCommonWord = &wordList.words[i];
            }
        }
        if (mostCommonWord->count > 5) {
            return 1;
        }
    }
    return 0;
}

int main() {
    char input[1000];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (is_spam(input)) {
            printf("Spam\n");
        } else {
            printf("Not Spam\n");
        }
    }
    return 0;
}