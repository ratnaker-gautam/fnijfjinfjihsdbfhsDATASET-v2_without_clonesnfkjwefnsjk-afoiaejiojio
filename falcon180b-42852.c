//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initialize_word_frequency(WordFrequency *word_frequency) {
    memset(word_frequency, 0, sizeof(WordFrequency) * MAX_WORDS);
}

void update_word_frequency(WordFrequency *word_frequency, const char *word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word_frequency[i].word, word) == 0) {
            word_frequency[i].count++;
            return;
        }
    }
    strncpy(word_frequency[MAX_WORDS - 1].word, word, MAX_WORD_LENGTH);
    word_frequency[MAX_WORDS - 1].count = 1;
}

void print_word_frequency(const WordFrequency *word_frequency) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_frequency[i].count > 0) {
            printf("%s: %d\n", word_frequency[i].word, word_frequency[i].count);
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    WordFrequency word_frequency[MAX_WORDS];
    initialize_word_frequency(word_frequency);

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i, j;
        char *word = strtok(line, " \t\n\r\f\v.\?\!,\;:\"");
        while (word!= NULL) {
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            update_word_frequency(word_frequency, word);
            word = strtok(NULL, " \t\n\r\f\v.\?\!,\;:\"");
        }
    }

    fclose(file);
    print_word_frequency(word_frequency);

    return 0;
}