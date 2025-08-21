//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_count_t;

word_count_t words[MAX_WORDS];
int num_words = 0;

void add_word(char* word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words exceeded.\n");
        exit(1);
    }
    strcpy(words[num_words].word, word);
    words[num_words].count = 1;
    num_words++;
}

void print_word_counts() {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int is_word_character(char c) {
    return isalnum(c) || c == '_';
}

void process_line(char* line) {
    char* word_start = line;
    while (*word_start!= '\0') {
        if (is_word_character(*word_start)) {
            char* word_end = word_start;
            while (is_word_character(*word_end)) {
                word_end++;
            }
            add_word(word_start);
            word_start = word_end;
        } else {
            word_start++;
        }
    }
}

int main() {
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, stdin)!= NULL) {
        process_line(line);
    }
    print_word_counts();
    return 0;
}