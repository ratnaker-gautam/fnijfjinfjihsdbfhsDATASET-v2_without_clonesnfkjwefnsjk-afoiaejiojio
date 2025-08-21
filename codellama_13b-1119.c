//Code Llama-13B DATASET v1.0 Category: Syntax parsing ; Style: detailed
#include <stdio.h>
#include <string.h>

struct Token {
    char type;
    char value[20];
};

void parse(char *input, struct Token *tokens, int *num_tokens) {
    int i = 0;
    int j = 0;
    int k = 0;
    char c;
    while ((c = input[i++]) != '\0') {
        if (c == ' ' || c == '\t' || c == '\n') {
            continue;
        } else if (c == '(') {
            tokens[j].type = '(';
            tokens[j].value[k++] = c;
            tokens[j].value[k] = '\0';
            j++;
        } else if (c == ')') {
            tokens[j].type = ')';
            tokens[j].value[k++] = c;
            tokens[j].value[k] = '\0';
            j++;
        } else if (c >= 'a' && c <= 'z') {
            tokens[j].type = 'a';
            tokens[j].value[k++] = c;
            tokens[j].value[k] = '\0';
            j++;
        } else if (c >= '0' && c <= '9') {
            tokens[j].type = '0';
            tokens[j].value[k++] = c;
            tokens[j].value[k] = '\0';
            j++;
        } else if (c == '+' || c == '-' || c == '*' || c == '/') {
            tokens[j].type = c;
            tokens[j].value[k++] = c;
            tokens[j].value[k] = '\0';
            j++;
        }
    }
    *num_tokens = j;
}

int main() {
    char input[] = "1 + 2 * 3";
    struct Token tokens[10];
    int num_tokens;
    parse(input, tokens, &num_tokens);
    for (int i = 0; i < num_tokens; i++) {
        printf("%c: %s\n", tokens[i].type, tokens[i].value);
    }
    return 0;
}