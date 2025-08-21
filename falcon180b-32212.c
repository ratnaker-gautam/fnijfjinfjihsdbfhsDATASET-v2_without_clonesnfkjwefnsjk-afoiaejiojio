//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/timeb.h>

#define MAX_LINE_LENGTH 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize_word_counts(WordCount* word_counts) {
    for (int i = 0; i < 26; i++) {
        word_counts[i].count = 0;
        strcpy(word_counts[i].word, "");
    }
}

void update_word_counts(WordCount* word_counts, char* word) {
    char first_letter = tolower(word[0]);
    if (isalpha(first_letter)) {
        int index = first_letter - 'a';
        word_counts[index].count++;
    }
}

void print_word_counts(WordCount* word_counts) {
    for (int i = 0; i < 26; i++) {
        if (word_counts[i].count > 0) {
            printf("%c: %d\n", 'a' + i, word_counts[i].count);
        }
    }
}

int main() {
    char input_buffer[MAX_LINE_LENGTH];
    char word_buffer[MAX_WORD_LENGTH];
    WordCount word_counts[26];

    initialize_word_counts(word_counts);

    while (fgets(input_buffer, MAX_LINE_LENGTH, stdin)!= NULL) {
        char* token = strtok(input_buffer, ",.?!;:");
        while (token!= NULL) {
            strcpy(word_buffer, token);
            update_word_counts(word_counts, word_buffer);
            token = strtok(NULL, ",.?!;:");
        }
    }

    print_word_counts(word_counts);

    return 0;
}