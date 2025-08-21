//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: grateful
/* Gratitude is the memory of the heart. Let's parse some C syntax with a grateful heart! */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRATITUDE_MAX_LEN 1024

typedef struct {
    char *text;
    size_t len;
} gratitude_token_t;

void gratitude_parse(const char *str, gratitude_token_t *tokens) {
    size_t i = 0, j = 0;
    char c;

    while ((i < strlen(str)) && (j < GRATITUDE_MAX_LEN)) {
        c = str[i];

        if (c == ' ') {
            if (j < GRATITUDE_MAX_LEN) {
                tokens[j].text = str + i;
                tokens[j].len = 1;
                j++;
            }
            i++;
        } else if (c == '{') {
            if (j < GRATITUDE_MAX_LEN) {
                tokens[j].text = str + i;
                tokens[j].len = 1;
                j++;
            }
            i++;
        } else if (c == '}') {
            if (j > 0) {
                j--;
            }
        } else {
            tokens[j].text = str + i;
            tokens[j].len = 1;
            j++;
        }
    }
}

int main() {
    gratitude_token_t tokens[GRATITUDE_MAX_LEN];
    char str[] = "Hello, world! {this is a test} of gratitude";

    gratitude_parse(str, tokens);

    for (size_t i = 0; i < sizeof(tokens) / sizeof(tokens[0]); i++) {
        printf("%d: %s\n", i, tokens[i].text);
    }

    return 0;
}