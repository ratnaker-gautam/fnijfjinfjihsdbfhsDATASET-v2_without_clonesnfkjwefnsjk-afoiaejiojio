//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_SENTENCES 100
#define MAX_TOKENS 100
#define MAX_SUMMARY_TOKENS 50

int main(int argc, char *argv[]) {
    char input[MAX_TOKENS];
    char output[MAX_SUMMARY_TOKENS];
    int words_count, sentences_count, summary_tokens_count;

    if (argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        printf("Error opening input file\n");
        return 1;
    }

    words_count = sentences_count = summary_tokens_count = 0;
    while (fgets(input, MAX_TOKENS, fp)) {
        words_count++;
        sentences_count++;
        if (strlen(input) > 0 && input[strlen(input) - 1] == '.' || input[strlen(input) - 1] == '?' || input[strlen(input) - 1] == '!') {
            summary_tokens_count++;
        }
    }
    fclose(fp);

    if (words_count < MAX_WORDS || sentences_count < MAX_SENTENCES || summary_tokens_count < MAX_SUMMARY_TOKENS) {
        printf("Input file is too short to generate a summary\n");
        return 1;
    }

    summary_tokens_count = words_count * 0.1;
    if (summary_tokens_count < MAX_SUMMARY_TOKENS) {
        summary_tokens_count = MAX_SUMMARY_TOKENS;
    }

    char *tokens[MAX_SUMMARY_TOKENS];
    int i, j;
    for (i = 0; i < MAX_SUMMARY_TOKENS; i++) {
        tokens[i] = (char *)malloc(MAX_TOKENS * sizeof(char));
        tokens[i][0] = '\0';
    }

    fp = fopen(argv[1], "r");
    if (!fp) {
        printf("Error opening input file\n");
        return 1;
    }

    for (i = 0; i < MAX_SUMMARY_TOKENS; i++) {
        while (fgets(input, MAX_TOKENS, fp)) {
            if (strlen(input) > 0 && input[strlen(input) - 1] == '.' || input[strlen(input) - 1] == '?' || input[strlen(input) - 1] == '!') {
                break;
            }
            for (j = 0; j < strlen(input); j++) {
                if (isspace(input[j])) {
                    input[j] = '\0';
                    strcat(tokens[i], input);
                    break;
                }
            }
        }
    }
    fclose(fp);

    for (i = 0; i < MAX_SUMMARY_TOKENS; i++) {
        if (strlen(tokens[i]) > 0) {
            printf("%s\n", tokens[i]);
        }
    }

    return 0;
}