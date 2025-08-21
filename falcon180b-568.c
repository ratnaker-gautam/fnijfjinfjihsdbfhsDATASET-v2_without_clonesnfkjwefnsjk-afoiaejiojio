//Falcon-180B DATASET v1.0 Category: Text processing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

/* Function prototypes */
void tokenize(char *line, char **tokens);
int is_palindrome(char *word);
int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    char *tokens[MAX_WORD_LENGTH];
    int num_tokens;
    int i;
    int num_palindromes = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        num_tokens = 0;
        tokenize(line, tokens);

        for (i = 0; i < num_tokens; i++) {
            if (is_palindrome(tokens[i])) {
                printf("%s\n", tokens[i]);
                num_palindromes++;
            }
        }
    }

    fclose(fp);

    printf("Number of palindromes found: %d\n", num_palindromes);

    return 0;
}

void tokenize(char *line, char **tokens) {
    char *token;
    int num_tokens = 0;

    token = strtok(line, ",.?!;:");
    while (token!= NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, ",.?!;:");
    }

    tokens[num_tokens] = NULL;
}

int is_palindrome(char *word) {
    int i;
    int j;
    int len;

    len = strlen(word);
    for (i = 0, j = len - 1; i < j; i++, j--) {
        if (word[i]!= word[j]) {
            return 0;
        }
    }

    return 1;
}