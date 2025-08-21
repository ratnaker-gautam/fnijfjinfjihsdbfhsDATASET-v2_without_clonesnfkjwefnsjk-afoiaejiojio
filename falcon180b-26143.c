//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize_word_counts(WordCount counts[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        counts[i].count = 0;
    }
}

void print_word_counts(WordCount counts[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (counts[i].count > 0) {
            printf("%s: %d\n", counts[i].word, counts[i].count);
        }
    }
}

void add_word_to_counts(WordCount counts[], char word[]) {
    int word_length = strlen(word);
    if (word_length > MAX_WORD_LENGTH) {
        printf("Error: Word \"%s\" is too long.\n", word);
        return;
    }
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(counts[i].word, word) == 0) {
            counts[i].count++;
            return;
        }
    }
    for (int i = 0; i < MAX_WORDS; i++) {
        if (counts[i].count == 0) {
            strcpy(counts[i].word, word);
            counts[i].count = 1;
            return;
        }
    }
    printf("Error: Maximum number of words reached.\n");
}

int main() {
    char line[1000];
    WordCount counts[MAX_WORDS];
    initialize_word_counts(counts);
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        int word_start = 0;
        while (isspace(line[word_start])) {
            word_start++;
        }
        char word[MAX_WORD_LENGTH];
        int word_length = 0;
        while (!isspace(line[word_start]) && word_length < MAX_WORD_LENGTH) {
            word[word_length++] = tolower(line[word_start++]);
        }
        word[word_length] = '\0';
        add_word_to_counts(counts, word);
    }
    print_word_counts(counts);
    return 0;
}