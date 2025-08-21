//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

typedef struct {
    char *word;
    int count;
} WordFrequency;

void read_file(FILE *file, char *line, int max_size) {
    int ch;
    int i = 0;

    while ((ch = getc(file))!= EOF && i < max_size - 1) {
        if (isalpha(ch)) {
            line[i++] = tolower(ch);
        }
    }

    line[i] = '\0';
}

void update_word_frequency(WordFrequency *word_freq, char *word) {
    int i;

    for (i = 0; i < word_freq->count; i++) {
        if (strcmp(word_freq->word[i], word) == 0) {
            word_freq->count++;
            return;
        }
    }

    word_freq->word[word_freq->count] = strdup(word);
    word_freq->count++;
}

void print_word_frequency(WordFrequency *word_freq, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_freq->word[i], word_freq->count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_SIZE];
    WordFrequency word_freq = {0};

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            update_word_frequency(&word_freq, word);
            word = strtok(NULL, ",.?!;:");
        }
    }

    print_word_frequency(&word_freq, word_freq.count);

    return 0;
}