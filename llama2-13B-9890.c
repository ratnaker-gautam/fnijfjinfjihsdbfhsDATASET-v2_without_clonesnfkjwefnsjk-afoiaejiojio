//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WORD_SEPARATOR " "
#define MAX_WORD_LENGTH 20

void count_words(char *str, int *word_count);
void recursive_count_words(char *str, int depth, int *word_count);

int main() {
    char str[100];
    int word_count = 0;

    printf("Enter a sentence or phrase: ");
    fgets(str, 100, stdin);

    recursive_count_words(str, 0, &word_count);

    printf("There are %d words in your input.\n", word_count);

    return 0;
}

void count_words(char *str, int *word_count) {
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        if (isalpha(str[i]) && str[i] != ' ' && str[i] != '\n') {
            (*word_count)++;
        }
    }
}

void recursive_count_words(char *str, int depth, int *word_count) {
    if (depth == 0) {
        count_words(str, word_count);
    } else {
        int word_start = 0;
        int word_end = 0;
        for (int i = 0; str[i] != '\0'; i++) {
            if (isalpha(str[i]) && str[i] != ' ' && str[i] != '\n') {
                word_end = i;
                break;
            }
        }
        recursive_count_words(str + word_start, depth - 1, word_count);
        (*word_count)++;
        recursive_count_words(str + word_end, depth - 1, word_count);
    }
}