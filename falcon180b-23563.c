//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 2048

int is_valid_char(char c) {
    if ((c >= 'a' && c <= 'z') ||
        (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') ||
        c == '-' || c == '.' || c == '_' || c == '~' || c == '!' || c == '$' || c == '&' || c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' || c == ',' || c == ';' || c == '=' || c == '?' || c == '@') {
        return 1;
    } else {
        return 0;
    }
}

int is_reserved_char(char c) {
    if (c == ';' || c == '?' || c == ':' || c == '@' || c == '&' || c == '=' || c == '+' || c == '$' || c == ',' || c == '/' || c == '?' || c == '%' || c == '#') {
        return 1;
    } else {
        return 0;
    }
}

void url_encode(char* input, char* output) {
    int i = 0, j = 0;
    while (input[i]) {
        if (is_valid_char(input[i])) {
            output[j++] = input[i];
        } else {
            sprintf(&output[j], "%%%02X", input[i]);
            j += 3;
        }
        i++;
    }
    output[j] = '\0';
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <url>\n", argv[0]);
        return 1;
    }

    char* input_url = argv[1];
    char* output_url = malloc(MAX_URL_LENGTH * sizeof(char));

    int input_length = strlen(input_url);
    int output_length = 0;

    url_encode(input_url, output_url);

    printf("Input URL: %s\n", input_url);
    printf("Output URL: %s\n", output_url);

    free(output_url);
    return 0;
}