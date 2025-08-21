//Falcon-180B DATASET v1.0 Category: Text processing ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 5000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void read_file(FILE *file, char *text) {
    int c;
    int index = 0;
    while ((c = fgetc(file))!= EOF) {
        if (isalpha(c)) {
            text[index++] = tolower(c);
        } else {
            text[index] = '\0';
            index = 0;
        }
    }
    text[index] = '\0';
}

void tokenize(char *text, char **tokens) {
    int i = 0;
    char *token = strtok(text, ",.?!;:");
    while (token!= NULL) {
        tokens[i++] = token;
        token = strtok(NULL, ",.?!;:");
    }
    tokens[i] = NULL;
}

void count_words(char **tokens, int num_tokens, WordFrequency *word_frequency, int max_words) {
    int i;
    for (i = 0; i < num_tokens && i < max_words; i++) {
        int j;
        for (j = 0; j < i; j++) {
            if (strcmp(tokens[i], tokens[j]) == 0) {
                word_frequency[i].count += word_frequency[j].count;
                break;
            }
        }
        if (j == i) {
            strcpy(word_frequency[i].word, tokens[i]);
            word_frequency[i].count = 1;
        }
    }
}

void print_word_frequency(WordFrequency *word_frequency, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequency[i].word, word_frequency[i].count);
    }
}

int main() {
    FILE *file;
    char text[MAX_WORD_LENGTH * 1000];
    char *tokens[MAX_WORDS];
    WordFrequency word_frequency[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    read_file(file, text);
    fclose(file);

    tokenize(text, tokens);

    count_words(tokens, strlen(text), word_frequency, MAX_WORDS);

    print_word_frequency(word_frequency, MAX_WORDS);

    return 0;
}