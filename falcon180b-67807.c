//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_SIZE 20

typedef struct {
    char word[MAX_WORD_SIZE];
    int frequency;
} WordFrequency;

void read_file(FILE *file, char *buffer, int max_size) {
    int ch;
    int index = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (index >= max_size - 1) {
            break;
        }
        buffer[index++] = tolower(ch);
    }
    buffer[index] = '\0';
}

void tokenize(char *sentence, char *tokens[], int max_tokens) {
    char *token = strtok(sentence, ",.?!;:");
    int index = 0;

    while (token!= NULL && index < max_tokens) {
        tokens[index++] = token;
        token = strtok(NULL, ",.?!;:");
    }
}

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void count_word_frequencies(char *sentence, WordFrequency *word_frequencies, int max_words) {
    char *tokens[MAX_WORDS];
    int num_tokens = 0;

    tokenize(sentence, tokens, MAX_WORDS);

    for (int i = 0; i < num_tokens; i++) {
        int found = 0;

        for (int j = 0; j < max_words &&!found; j++) {
            if (strcmp(tokens[i], word_frequencies[j].word) == 0) {
                word_frequencies[j].frequency++;
                found = 1;
            }
        }

        if (!found) {
            strcpy(word_frequencies[max_words - 1].word, tokens[i]);
            word_frequencies[max_words - 1].frequency = 1;
        }
    }
}

void print_word_frequencies(WordFrequency *word_frequencies, int num_words) {
    qsort(word_frequencies, num_words, sizeof(WordFrequency), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].frequency);
    }
}

int main() {
    FILE *input_file;
    char buffer[MAX_WORD_SIZE];
    char sentence[MAX_WORD_SIZE * 100];
    WordFrequency word_frequencies[MAX_WORDS];
    int num_words = 0;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(buffer, MAX_WORD_SIZE, input_file)!= NULL) {
        strcat(sentence, buffer);
    }

    fclose(input_file);

    count_word_frequencies(sentence, word_frequencies, MAX_WORDS);

    print_word_frequencies(word_frequencies, num_words);

    return 0;
}