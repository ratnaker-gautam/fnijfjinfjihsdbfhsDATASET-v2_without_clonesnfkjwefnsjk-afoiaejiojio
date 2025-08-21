//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORDS 100

void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; ++i) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

void process_line(char *line, char words[MAX_WORDS][MAX_LINE_LENGTH]) {
    int word_index = 0;
    char *token = strtok(line, " ,.;:!?");

    while (token != NULL) {
        strcpy(words[word_index], token);
        word_index++;
        token = strtok(NULL, " ,.;:!?");
    }

    for (int i = 0; i < word_index; ++i) {
        reverse_string(words[i]);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char words[MAX_WORDS][MAX_LINE_LENGTH];

    printf("Welcome to the Whimsical Word Reverser!\n");

    while (fgets(line, sizeof(line), stdin) != NULL) {
        process_line(line, words);

        for (int i = 0; i < strlen(line); ++i) {
            putchar(isalpha(line[i]) ? toupper(line[i]) : line[i]);
        }
        putchar('\n');

        for (int i = 0; i < strlen(line) + 1; ++i) {
            putchar('-');
        }
        putchar('\n');

        for (int i = 0; i < strlen(line) / 2; ++i) {
            int j = strlen(line) - i - 1;
            putchar(words[i][j]);
            putchar(words[i][i]);
        }
        putchar('\n');
    }

    return 0;
}