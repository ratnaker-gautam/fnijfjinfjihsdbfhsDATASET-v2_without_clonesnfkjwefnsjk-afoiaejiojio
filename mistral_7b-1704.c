//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: safe
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 50
#define SPECIAL_CHARS_LEN 15

char special_chars[SPECIAL_CHARS_LEN] = {0};
bool special_chars_initialized = false;

void init_special_chars() {
    int i = 0;
    if (!special_chars_initialized) {
        special_chars[i++] = '%';
        special_chars[i++] = '+';
        special_chars[i++] = '-';
        special_chars[i++] = '*';
        special_chars[i++] = '/';
        special_chars[i++] = '\\';
        special_chars[i++] = '|';
        special_chars[i++] = ' ';
        special_chars[i++] = '\t';
        special_chars[i++] = '\r';
        special_chars[i++] = '\n';
        special_chars[i++] = '\v';
        special_chars[i++] = '\f';
        special_chars[i++] = '\0';
        special_chars_initialized = true;
    }
}

int safe_gets(char *str, int size) {
    char c;
    int i = 0;
    init_special_chars();

    while (true) {
        c = getchar();
        if (c == EOF || c == '\n') {
            str[i] = '\0';
            return i;
        }

        if (i >= size - 1) {
            printf("Error: Input too long.\n");
            return -1;
        }

        str[i] = c;
        i++;

        if (strchr(special_chars, c) != NULL) {
            printf("Error: Special character detected: %c\n", c);
            return -1;
        }

        if (!isalnum(c) && c != ' ') {
            printf("Error: Invalid character detected: %c\n", c);
            return -1;
        }
    }
}

int main() {
    char input[MAX_INPUT_LENGTH] = {0};

    printf("Enter some input (maximum %d characters):\n", MAX_INPUT_LENGTH);

    int num_chars = safe_gets(input, MAX_INPUT_LENGTH);

    if (num_chars > 0) {
        printf("You entered: %s\n", input);
    }

    return 0;
}