//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 10000
#define MAX_FILE_SIZE (1024 * 1024 * 10)

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void read_file(FILE *file, char *buffer, int max_size) {
    int bytes_read = 0;
    while (1) {
        int c = fgetc(file);
        if (c == EOF) {
            break;
        }
        if (bytes_read >= max_size - 1) {
            break;
        }
        buffer[bytes_read++] = c;
    }
    buffer[bytes_read] = '\0';
}

void tokenize(char *buffer, WordFrequency *word_frequencies, int max_word_count) {
    char *word = strtok(buffer, ",.?!;:");
    int word_count = 0;
    while (word!= NULL && word_count < max_word_count) {
        int word_length = strlen(word);
        if (word_length > 0 && word_length <= MAX_WORD_LENGTH) {
            for (int i = 0; i < word_length; i++) {
                word[i] = tolower(word[i]);
            }
            int found = 0;
            for (int i = 0; i < word_count; i++) {
                if (strcmp(word_frequencies[i].word, word) == 0) {
                    word_frequencies[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                strncpy(word_frequencies[word_count].word, word, MAX_WORD_LENGTH);
                word_frequencies[word_count].count = 1;
                word_count++;
            }
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void print_word_frequencies(WordFrequency *word_frequencies, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char buffer[MAX_FILE_SIZE];
    read_file(file, buffer, MAX_FILE_SIZE);

    WordFrequency word_frequencies[MAX_WORD_COUNT];
    int num_words = 0;

    tokenize(buffer, word_frequencies, MAX_WORD_COUNT);

    print_word_frequencies(word_frequencies, num_words);

    fclose(file);
    return 0;
}