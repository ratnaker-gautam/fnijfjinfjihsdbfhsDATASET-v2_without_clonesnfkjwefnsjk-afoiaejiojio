//Falcon-180B DATASET v1.0 Category: Data mining ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE *file, char *buffer, int max_size) {
    int ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (i < max_size - 1) {
            buffer[i++] = tolower(ch);
        }
    }

    buffer[i] = '\0';
}

void process_word(char *word, int word_length, WordCount *word_counts, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            return;
        }
    }

    if (num_words >= MAX_WORDS) {
        return;
    }

    strncpy(word_counts[num_words].word, word, MAX_WORD_LENGTH);
    word_counts[num_words].count = 1;
    num_words++;
}

void print_word_counts(WordCount *word_counts, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[1024];
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        char *word = strtok(buffer, ",.!?;:\"'");

        while (word!= NULL) {
            process_word(word, strlen(word), word_counts, num_words);
            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    print_word_counts(word_counts, num_words);

    return 0;
}