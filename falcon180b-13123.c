//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_COUNT 1000
#define LOWER_CASE_A 97
#define LOWER_CASE_Z 122

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    int i = 0;
    char *token = NULL;
    int word_length = 0;

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Remove newline character
    sentence[strcspn(sentence, "\n")] = '\0';

    // Convert sentence to lowercase
    for (i = 0; i < strlen(sentence); i++) {
        if (sentence[i] >= LOWER_CASE_A && sentence[i] <= LOWER_CASE_Z) {
            sentence[i] -= 32;
        }
    }

    printf("Original sentence: %s\n", sentence);

    // Tokenize sentence
    token = strtok(sentence, " ");
    while (token!= NULL) {
        // Convert word to lowercase
        for (i = 0; i < strlen(token); i++) {
            if (token[i] >= LOWER_CASE_A && token[i] <= LOWER_CASE_Z) {
                token[i] -= 32;
            }
        }

        // Check if word is a cat word
        if (strstr(token, "cat")!= NULL) {
            printf("Cat word found: %s\n", token);
        }

        word_count++;
        if (word_count > MAX_WORD_COUNT) {
            printf("Maximum word count exceeded.\n");
            break;
        }

        // Check if word length is within bounds
        word_length = strlen(token);
        if (word_length > MAX_WORD_LENGTH) {
            printf("Maximum word length exceeded.\n");
            break;
        }

        // Append word to array
        strcpy(word, token);
    }

    printf("Number of words: %d\n", word_count);

    return 0;
}