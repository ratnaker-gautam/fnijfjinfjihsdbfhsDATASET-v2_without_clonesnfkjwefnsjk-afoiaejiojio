//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 30

typedef struct word {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void add_word(char* word) {
    if (num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        return;
    }

    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    strcpy(words[num_words].word, word);
    words[num_words].count = 1;
    num_words++;
}

void print_word_counts() {
    printf("Word counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        int len = strlen(input);
        if (len > MAX_WORD_LENGTH) {
            printf("Error: Word is too long.\n");
            continue;
        }

        char* word = input;
        while (*word!= '\0') {
            if (!isalpha(*word)) {
                printf("Error: Word contains non-alphabetic characters.\n");
                break;
            }
            word++;
        }

        if (*word == '\0') {
            add_word(input);
        }
    }

    print_word_counts();

    return 0;
}