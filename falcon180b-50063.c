//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 20
#define MAX_SENTENCE_SIZE 100

// Function to tokenize the input sentence
void tokenize(char *sentence, char **tokens) {
    int i = 0, j = 0;
    char *token;

    token = strtok(sentence, " ");
    while(token!= NULL) {
        tokens[i] = malloc(MAX_WORD_SIZE * sizeof(char));
        strcpy(tokens[i], token);
        i++;
        token = strtok(NULL, " ");
    }
    tokens[i] = NULL;
}

// Function to translate the tokens from English to Cat language
void translate(char **tokens) {
    int i = 0;

    while(tokens[i]!= NULL) {
        printf("Cat: ");
        for(int j = 0; j < strlen(tokens[i]); j++) {
            if(isalpha(tokens[i][j])) {
                printf("%c", tokens[i][j] + 'a' - 'A');
            } else {
                printf("%c", tokens[i][j]);
            }
        }
        printf("\n");
        i++;
    }
}

int main() {
    char sentence[MAX_SENTENCE_SIZE];
    char *tokens[MAX_SENTENCE_SIZE/2]; // Assuming maximum 2 words per sentence

    printf("Enter a sentence in English: ");
    fgets(sentence, MAX_SENTENCE_SIZE, stdin);
    sentence[strcspn(sentence, "\n")] = '\0'; // Remove newline character

    tokenize(sentence, tokens);
    translate(tokens);

    return 0;
}