//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000 // Maximum number of words allowed
#define MAX_WORD_LENGTH 50 // Maximum length of a word

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void read_file(FILE *file, char *buffer, int buffer_size) {
    int ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (i >= buffer_size - 1) {
            printf("Buffer overflow. File is too large.\n");
            exit(1);
        }
        buffer[i++] = ch;
    }
    buffer[i] = '\0';
}

void tokenize(char *buffer, WordFrequency *word_frequencies, int num_words) {
    char *word = strtok(buffer, ",.?!;:");
    while (word!= NULL && num_words < MAX_WORDS) {
        int len = strlen(word);
        if (len > MAX_WORD_LENGTH) {
            printf("Word is too long. Ignoring...\n");
        } else {
            for (int j = 0; j < len; j++) {
                if (!isalpha(word[j])) {
                    word[j] = '\0';
                    len = j;
                    break;
                }
            }
            WordFrequency *existing_word = NULL;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(word_frequencies[i].word, word) == 0) {
                    existing_word = &word_frequencies[i];
                    break;
                }
            }
            if (existing_word == NULL) {
                if (num_words >= MAX_WORDS) {
                    printf("Maximum number of words reached. Ignoring...\n");
                } else {
                    strcpy(existing_word->word, word);
                    existing_word->frequency = 1;
                    num_words++;
                }
            } else {
                existing_word->frequency++;
            }
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void print_word_frequencies(WordFrequency *word_frequencies, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    char buffer[MAX_WORD_LENGTH * 1000]; // 1000 is an arbitrary buffer size
    read_file(file, buffer, sizeof(buffer));
    fclose(file);
    WordFrequency word_frequencies[MAX_WORDS];
    int num_words = 0;
    tokenize(buffer, word_frequencies, num_words);
    print_word_frequencies(word_frequencies, num_words);
    return 0;
}