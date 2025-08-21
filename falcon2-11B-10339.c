//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 100

int is_alpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int is_num(char c) {
    return (c >= '0' && c <= '9');
}

int is_punc(char c) {
    return (c == '.' || c == ',' || c == '!' || c == '?');
}

int main() {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int num_words = 0;

    printf("Enter a sentence (end with a dot or press Ctrl+D): ");
    fflush(stdout);

    while (1) {
        char c = getchar();
        if (c == '.') break;
        if (c == EOF) break;
        words[num_words][num_words] = c;
        num_words++;
    }

    words[num_words][num_words] = '\0';
    num_words--;

    int i, j;
    for (i = 0; i < num_words; i++) {
        int is_correct = 1;
        int len = strlen(words[i]);
        for (j = 0; j < len; j++) {
            if (is_alpha(words[i][j]) == 0) {
                is_correct = 0;
                break;
            }
        }
        if (is_correct) {
            printf("%s is correct.\n", words[i]);
        } else {
            printf("%s is incorrect.\n", words[i]);
        }
    }

    return 0;
}