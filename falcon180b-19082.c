//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

int main(int argc, char **argv) {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    int char_count = 0;
    int line_count = 0;
    int longest_word_length = 0;
    char longest_word[MAX_WORD_LENGTH];

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isspace(ch)) {
            if (strlen(word) > 0) {
                strcpy(longest_word, word);
                longest_word_length = strlen(word);
            }
            word[0] = '\0';
            char_count++;
        } else {
            strncat(word, &ch, 1);
            if (strlen(word) > longest_word_length) {
                strcpy(longest_word, word);
                longest_word_length = strlen(word);
            }
        }
        if (ch == '\n') {
            line_count++;
        }
    }

    if (strlen(word) > 0) {
        strcpy(longest_word, word);
        longest_word_length = strlen(word);
    }

    printf("Total words: %d\n", word_count);
    printf("Total characters: %d\n", char_count);
    printf("Total lines: %d\n", line_count);
    printf("Longest word: %s (%d characters)\n", longest_word, longest_word_length);

    fclose(file);
    return 0;
}