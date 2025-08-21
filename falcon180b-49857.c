//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LEN 1000

void reverse_string(char* str) {
    int len = strlen(str);
    char* reversed = malloc(sizeof(char) * (len + 1));

    for (int i = 0; i < len; i++) {
        reversed[i] = str[len - 1 - i];
    }

    reversed[len] = '\0';
    strcpy(str, reversed);
    free(reversed);
}

void remove_whitespace(char* str) {
    int len = strlen(str);
    char* new_str = malloc(sizeof(char) * (len - 1));
    int j = 0;

    for (int i = 0; i < len; i++) {
        if (!isspace(str[i])) {
            new_str[j++] = str[i];
        }
    }

    new_str[j] = '\0';
    strcpy(str, new_str);
    free(new_str);
}

void reverse_and_remove_whitespace(char* str) {
    reverse_string(str);
    remove_whitespace(str);
}

int main() {
    char input_str[MAX_STRING_LEN];

    printf("Enter a string: ");
    fgets(input_str, MAX_STRING_LEN, stdin);

    reverse_and_remove_whitespace(input_str);

    printf("Modified string: %s\n", input_str);

    return 0;
}