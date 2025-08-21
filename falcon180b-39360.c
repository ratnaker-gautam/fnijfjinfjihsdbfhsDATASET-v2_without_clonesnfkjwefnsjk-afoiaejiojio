//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: excited
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_t;

int is_alpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

void add_word(word_t* words, int num_words, char* word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[num_words - 1].word, word);
    words[num_words - 1].count = 1;
}

void print_word_counts(word_t* words, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    word_t words[MAX_NUM_WORDS];
    int num_words = 0;
    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        char* token = strtok(input, ",.!?;:");
        while (token!= NULL) {
            if (is_alpha(token[0])) {
                if (num_words >= MAX_NUM_WORDS) {
                    printf("Error: Too many words!\n");
                    return 1;
                }
                add_word(words, num_words, token);
                num_words++;
            }
            token = strtok(NULL, ",.!?;:");
        }
    }
    print_word_counts(words, num_words);
    return 0;
}