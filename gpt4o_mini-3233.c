//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int find_word(WordFrequency *words, int word_count, const char *word) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void add_word(WordFrequency *words, int *word_count, const char *word) {
    int index = find_word(words, *word_count, word);
    if (index != -1) {
        words[index].count++;
    } else {
        strcpy(words[*word_count].word, word);
        words[*word_count].count = 1;
        (*word_count)++;
    }
}

void print_word_frequencies(WordFrequency *words, int word_count) {
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void sort_words(WordFrequency *words, int word_count) {
    for (int i = 0; i < word_count - 1; i++) {
        for (int j = 0; j < word_count - i - 1; j++) {
            if (words[j].count < words[j + 1].count) {
                WordFrequency temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
}

void data_mining(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    WordFrequency words[MAX_WORDS];
    int word_count = 0;
    char word[MAX_WORD_LENGTH];

    while (fscanf(file, "%99s", word) == 1) {
        to_lowercase(word);
        add_word(words, &word_count, word);
    }

    fclose(file);

    sort_words(words, word_count);
    print_word_frequencies(words, word_count);

    printf("\nTop 5 most frequent words:\n");
    for (int i = 0; i < 5 && i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    data_mining(argv[1]);
    return 0;
}