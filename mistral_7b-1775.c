//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define WORD_SEPARATOR " ,.!?:;\"()[]{}<>\t\n"

void skip_whitespace(const char **str) {
    while (**str && isspace((unsigned char)**str)) {
        (*str)++;
    }
}

int is_word_separator(char c) {
    int i;
    for (i = 0; WORD_SEPARATOR[i]; i++) {
        if (WORD_SEPARATOR[i] == c) {
            return 1;
        }
    }
    return 0;
}

void get_next_word(const char **str, char word[], int *length) {
    int i = 0;
    skip_whitespace(str);

    if (**str == '\0') {
        *length = 0;
        return;
    }

    if (is_word_separator((unsigned char)**str)) {
        (*str)++;
        *length = 0;
        return;
    }

    word[0] = (char)**str;
    (*str)++;

    while (!is_word_separator((unsigned char)**str) && (*length < MAX_WORD_LENGTH)) {
        word[*length++] = (char)**str;
        (*str)++;
    }

    word[*length] = '\0';
}

int count_words(const char *str) {
    char word[MAX_WORD_LENGTH];
    int length, count = 0;

    while (*str) {
        get_next_word(&str, word, &length);
        if (length > 0) {
            count++;
        }
    }

    return count;
}

int main(void) {
    char input[1024];
    int word_count;

    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);

    word_count = count_words(input);

    printf("Number of words: %d\n", word_count);

    return EXIT_SUCCESS;
}