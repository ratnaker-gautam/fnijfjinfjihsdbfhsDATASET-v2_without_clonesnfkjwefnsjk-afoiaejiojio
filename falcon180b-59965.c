//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 50000
#define MAX_FILE_SIZE (100 * 1024 * 1024) // 100 MB

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int frequency;
} WordFrequency;

void read_file(FILE *file, char *buffer, int max_size) {
    int ch;
    int index = 0;

    while ((ch = fgetc(file))!= EOF && index < max_size - 1) {
        if (isalpha(ch)) {
            buffer[index++] = tolower(ch);
        }
    }

    buffer[index] = '\0';
}

void process_word(char *word, int word_length, WordFrequency *word_frequency, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        if (strcmp(word_frequency[i].word, word) == 0) {
            word_frequency[i].frequency++;
            return;
        }
    }

    if (num_words >= MAX_NUM_WORDS) {
        printf("Error: Maximum number of words (%d) exceeded.\n", MAX_NUM_WORDS);
        exit(1);
    }

    strcpy(word_frequency[num_words].word, word);
    word_frequency[num_words].frequency = 1;
    num_words++;
}

void print_word_frequencies(WordFrequency *word_frequency, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequency[i].word, word_frequency[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[MAX_FILE_SIZE];
    int max_size = MAX_FILE_SIZE;
    WordFrequency word_frequency[MAX_NUM_WORDS];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    read_file(file, buffer, max_size);
    fclose(file);

    char *word = strtok(buffer, ",.?!;:");

    while (word!= NULL) {
        process_word(word, strlen(word), word_frequency, num_words);
        word = strtok(NULL, ",.?!;:");
    }

    print_word_frequencies(word_frequency, num_words);

    return 0;
}