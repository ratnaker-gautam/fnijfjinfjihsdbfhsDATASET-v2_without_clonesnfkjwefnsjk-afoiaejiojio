//Falcon-180B DATASET v1.0 Category: Text processing ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize_word_counts(WordCount* word_counts) {
    for (int i = 0; i < 26; i++) {
        sprintf(word_counts[i].word, "a%d", i);
        word_counts[i].count = 0;
    }
}

bool is_alpha(char c) {
    return (c >= 'a' && c <= 'z');
}

void process_line(char* line, WordCount* word_counts) {
    int i = 0;
    while (line[i]) {
        if (is_alpha(line[i])) {
            int j = 0;
            while (is_alpha(line[i])) {
                i++;
                if (j == MAX_WORD_LENGTH) {
                    break;
                }
                word_counts[line[i] - 'a'].count++;
            }
        } else {
            i++;
        }
    }
}

void print_word_counts(WordCount* word_counts) {
    for (int i = 0; i < 26; i++) {
        if (word_counts[i].count) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    WordCount word_counts[26];

    initialize_word_counts(word_counts);

    printf("Enter text:\n");
    fgets(line, MAX_LINE_LENGTH, stdin);

    process_line(line, word_counts);

    print_word_counts(word_counts);

    return 0;
}