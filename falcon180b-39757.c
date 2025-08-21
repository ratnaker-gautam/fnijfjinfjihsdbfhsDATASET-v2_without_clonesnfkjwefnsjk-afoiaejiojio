//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *word;
    int count;
} Token;

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[1024];
    char *token;
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;
    int i;

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    // Read input file line by line
    while (fgets(line, sizeof(line), input_file)!= NULL) {
        // Tokenize line
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Convert token to lowercase
            for (i = 0; i < strlen(token); i++) {
                token[i] = tolower(token[i]);
            }
            // Check if token is already in array
            int found = 0;
            for (i = 0; i < num_tokens; i++) {
                if (strcmp(tokens[i].word, token) == 0) {
                    tokens[i].count++;
                    found = 1;
                    break;
                }
            }
            // Add token to array if not already in array
            if (!found) {
                if (num_tokens >= MAX_TOKENS) {
                    printf("Error: too many tokens.\n");
                    exit(1);
                }
                tokens[num_tokens].word = strdup(token);
                tokens[num_tokens].count = 1;
                num_tokens++;
            }
            // Get next token
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Close input file
    fclose(input_file);

    // Sort tokens by frequency
    for (i = 0; i < num_tokens - 1; i++) {
        for (int j = i + 1; j < num_tokens; j++) {
            if (tokens[j].count > tokens[i].count) {
                Token temp = tokens[i];
                tokens[i] = tokens[j];
                tokens[j] = temp;
            }
        }
    }

    // Print tokens
    printf("Tokens sorted by frequency:\n");
    for (i = 0; i < num_tokens; i++) {
        printf("%s: %d\n", tokens[i].word, tokens[i].count);
    }

    // Free memory
    for (i = 0; i < num_tokens; i++) {
        free(tokens[i].word);
    }
    free(tokens);

    return 0;
}