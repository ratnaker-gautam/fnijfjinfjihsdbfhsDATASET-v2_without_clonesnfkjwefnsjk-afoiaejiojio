//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_CHAR 128
char char_count[MAX_CHAR] = {0};

void process_string(char *str) {
    int str_len = strlen(str);
    for (int i = 0; i < str_len; ++i) {
        char current_char = str[i];
        if (isalpha(current_char)) {
            current_char = tolower(current_char);
            char_count[current_char]++;
        }
    }
}

bool is_empty(char *str) {
    if (*str == '\0') {
        return true;
    }
    return false;
}

void print_frequency(char char_name) {
    if (char_name >= 'a' && char_name <= 'z') {
        printf("\033[1;31m%c:\033[0m ", char_name);
        printf("%d\n", char_count[char_name]);
    }
}

int main() {
    char input_string[100];
    printf("Enter a string: ");
    fgets(input_string, sizeof(input_string), stdin);

    process_string(input_string);

    printf("\nCharacter frequencies:\n");
    for (int i = 0; i < MAX_CHAR; ++i) {
        if (!is_empty((char *)&i + 1)) {
            print_frequency(i);
        }
    }

    return 0;
}