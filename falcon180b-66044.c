//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

int is_valid_word(char *word) {
    int length = strlen(word);
    if (length == 0 || length > MAX_WORD_LENGTH) {
        return 0;
    }
    for (int i = 0; i < length; i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }
    return 1;
}

int is_valid_sentence(char *sentence) {
    int length = strlen(sentence);
    if (length == 0 || length > MAX_SENTENCE_LENGTH) {
        return 0;
    }
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        if (!is_valid_word(token)) {
            return 0;
        }
        token = strtok(NULL, " ");
    }
    return 1;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    int word_count = 0;
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        if (is_valid_word(token)) {
            word_count++;
        }
        token = strtok(NULL, " ");
    }
    printf("The sentence contains %d valid words.\n", word_count);
    return 0;
}