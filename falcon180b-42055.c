//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize_word_counts(WordCount* word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        word_counts[i].word[0] = '\0';
        word_counts[i].count = 0;
    }
}

void process_word(char* word, WordCount* word_counts) {
    char lowercase_word[MAX_WORD_LENGTH];
    strcpy(lowercase_word, word);
    for (int i = 0; i < strlen(lowercase_word); i++) {
        lowercase_word[i] = tolower(lowercase_word[i]);
    }

    int index = 0;
    while (strcmp(word_counts[index].word, lowercase_word)!= 0 && index < MAX_WORDS - 1) {
        index++;
    }

    if (index == MAX_WORDS - 1) {
        printf("Error: Maximum number of words reached.\n");
        return;
    }

    strcpy(word_counts[index].word, lowercase_word);
    word_counts[index].count++;
}

void print_word_counts(WordCount* word_counts) {
    printf("Word Counts:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word[0]!= '\0') {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    char input_buffer[MAX_WORD_LENGTH * 10];
    WordCount word_counts[MAX_WORDS];

    initialize_word_counts(word_counts);

    printf("Enter text to be processed:\n");
    fgets(input_buffer, sizeof(input_buffer), stdin);

    char* token = strtok(input_buffer, ",.?!;:");
    while (token!= NULL) {
        process_word(token, word_counts);
        token = strtok(NULL, ",.?!;:");
    }

    print_word_counts(word_counts);

    return 0;
}