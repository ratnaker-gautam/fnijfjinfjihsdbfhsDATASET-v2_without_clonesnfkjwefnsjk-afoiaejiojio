//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 1024

typedef struct {
    char *token;
    int len;
} token_t;

void parse_c_syntax(char *src) {
    token_t tokens[MAX_LEN];
    int num_tokens = 0;

    char *ptr = src;
    char *end = ptr + strlen(src);

    while (ptr < end) {
        char cur = *ptr;

        if (cur == ' ' || cur == '\t' || cur == '\r' || cur == '\n') {
            continue;
        }

        if (cur == '{') {
            num_tokens++;
        } else if (cur == '}') {
            num_tokens--;
        }

        if (num_tokens == 0) {
            break;
        }

        tokens[num_tokens - 1].token = ptr;
        tokens[num_tokens - 1].len = 1;

        while (ptr < end && *ptr != '}') {
            if (*ptr == ' ') {
                tokens[num_tokens - 1].len++;
            }
            ptr++;
        }

        if (ptr == end) {
            tokens[num_tokens - 1].len++;
        }
    }

    if (num_tokens == 0) {
        printf("No syntax errors found.\n");
    } else {
        printf("Syntax errors found:\n");
        for (int i = 0; i < num_tokens; i++) {
            printf("Token %d: %s (len %d)\n", i, tokens[i].token, tokens[i].len);
        }
    }
}

int main() {
    char src[] = "int main() { return 0; }";
    parse_c_syntax(src);
    return 0;
}