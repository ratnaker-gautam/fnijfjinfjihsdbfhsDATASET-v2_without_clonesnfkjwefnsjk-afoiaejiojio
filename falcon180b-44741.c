//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Dennis Ritchie
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100000
#define WORD_LENGTH 100

typedef struct {
    char word[WORD_LENGTH];
    int count;
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

void add_word(char *new_word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, new_word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Error: maximum number of words reached.\n");
        return;
    }
    strcpy(words[num_words].word, new_word);
    words[num_words].count = 1;
    num_words++;
}

void print_word_counts() {
    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }
}

int main() {
    char text[1000000];
    char word[WORD_LENGTH];
    int word_count = 0;
    char *ptr = text;

    printf("Enter text to analyze:\n");
    fgets(text, sizeof(text), stdin);

    for (int i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            strncpy(word, &text[i], WORD_LENGTH);
            word[strcspn(word, "\n\t ")] = '\0';
            add_word(word);
            word_count++;
        }
    }

    print_word_counts();

    return 0;
}