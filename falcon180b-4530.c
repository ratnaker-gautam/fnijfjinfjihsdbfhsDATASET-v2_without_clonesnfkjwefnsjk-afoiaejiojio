//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_WORD_LEN 100

typedef struct {
    char *word;
    char *translation;
} Token;

int main() {
    FILE *input_file, *output_file;
    char line[MAX_WORD_LEN];
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Read input file and store tokens
    while (fgets(line, MAX_WORD_LEN, input_file)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: Maximum number of tokens reached.\n");
                exit(1);
            }
            tokens[num_tokens].word = strdup(word);
            tokens[num_tokens].translation = NULL;
            num_tokens++;
            word = strtok(NULL, " ");
        }
    }

    // Translate tokens
    for (int i = 0; i < num_tokens; i++) {
        if (strcmp(tokens[i].word, "cat") == 0) {
            tokens[i].translation = strdup("gato");
        } else if (strcmp(tokens[i].word, "dog") == 0) {
            tokens[i].translation = strdup("perro");
        } else if (strcmp(tokens[i].word, "bird") == 0) {
            tokens[i].translation = strdup("pájaro");
        } else if (strcmp(tokens[i].word, "fish") == 0) {
            tokens[i].translation = strdup("pez");
        } else {
            tokens[i].translation = strdup("no translation");
        }
    }

    // Open output file
    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }

    // Write translations to output file
    for (int i = 0; i < num_tokens; i++) {
        fprintf(output_file, "%s ", tokens[i].translation);
    }

    fprintf(output_file, "\n");
    fclose(output_file);

    return 0;
}