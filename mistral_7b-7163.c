//MISTRAL-7B DATASET v1.0 Category: Cat Language Translator ; Style: random
#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char symbol;
    int value;
} token_t;

#define NUM_TOKENS 26
token_t tokens[NUM_TOKENS] = {
    {'C', 1}, {'a', 2}, {'t', 3}, {'(', 4}, {')', 5},
    {' ', 6}, {';', 7}, {':', 8}, {'=', 9}, {'+', 10},
    {'-', 11}, {'*', 12}, {'/', 13}, {'<', 14}, {'>', 15},
    {'{', 16}, {'}', 17}, {'|', 18}, {'&', 19}, {'%', 20},
    {'!', 21}, {'.', 22}, {'?', 23}, {'/', 24}, {'*', 25}
};

int main(int argc, char *argv[]) {
    int i, j, k;
    char input[100][100];
    char output[100][100];
    token_t *current_token;

    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    i = 0;
    while (fgets(input[i], sizeof(input[i]), fp) != NULL) {
        strcpy(output[i], input[i]);
        current_token = tokens;

        for (j = 0; input[i][j] != '\0'; j++) {
            if (isspace(input[i][j])) {
                continue;
            }

            for (k = 0; k < NUM_TOKENS; k++) {
                if (input[i][j] == tokens[k].symbol) {
                    sprintf(output[i], "%s%d%s", output[i], tokens[k].value, output[i] + j + 1);
                    current_token++;
                    break;
                }
            }

            if (k >= NUM_TOKENS) {
                sprintf(output[i], "%s%c%s", output[i], input[i][j], output[i] + j + 1);
            }
        }

        printf("%s\n", output[i]);
        i++;
    }

    fclose(fp);
    return 0;
}