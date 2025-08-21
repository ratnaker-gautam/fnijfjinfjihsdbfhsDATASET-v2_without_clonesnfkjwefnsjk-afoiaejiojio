//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

void read_file(FILE *file, WordFrequency *word_frequencies) {
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_length = 0;
    int in_word = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        for (int i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                if (!in_word) {
                    in_word = 1;
                    word_length = 0;
                }
                strncat(word, &line[i], 1);
                word_length++;
            } else {
                in_word = 0;
                if (word_length > 0) {
                    word[word_length] = '\0';
                    word_frequencies[word_frequencies->frequency].word = strdup(word);
                    word_frequencies->frequency++;
                    word_length = 0;
                }
            }
        }
        if (in_word) {
            word[word_length] = '\0';
            word_frequencies[word_frequencies->frequency].word = strdup(word);
            word_frequencies->frequency++;
            word_length = 0;
        }
    }
}

void display_frequencies(WordFrequency *word_frequencies) {
    for (int i = 0; i < word_frequencies->frequency; i++) {
        printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    WordFrequency word_frequencies[MAX_WORD_LENGTH];
    memset(word_frequencies, 0, sizeof(word_frequencies));

    read_file(file, word_frequencies);
    display_frequencies(word_frequencies);

    fclose(file);
    return 0;
}