//Falcon-180B DATASET v1.0 Category: Text processing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE *file, char *text) {
    char ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        text[i++] = tolower(ch);
    }

    text[i] = '\0';
}

void tokenize(char *text, char *words[], int num_words) {
    char *token;
    int i = 0;

    token = strtok(text, ",.?!;:");

    while (token!= NULL && i < num_words) {
        strcpy(words[i], token);
        i++;

        token = strtok(NULL, ",.?!;:");
    }
}

void count_words(char *words[], int num_words, WordCount counts[]) {
    int i;

    for (i = 0; i < num_words; i++) {
        int j;

        for (j = 0; j < MAX_WORDS; j++) {
            if (strcmp(words[i], counts[j].word) == 0) {
                counts[j].count++;
                break;
            }
        }

        if (j == MAX_WORDS) {
            strcpy(counts[j].word, words[i]);
            counts[j].count = 1;
        }
    }
}

void print_word_counts(WordCount counts[], int num_counts) {
    int i;

    for (i = 0; i < num_counts; i++) {
        printf("%s: %d\n", counts[i].word, counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char text[MAX_WORD_LENGTH * 100];
    char *words[MAX_WORDS];
    WordCount counts[MAX_WORDS];
    int num_words, num_counts;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    read_file(file, text);
    fclose(file);

    num_words = 0;
    tokenize(text, words, MAX_WORDS);
    count_words(words, num_words, counts);
    num_counts = num_words;

    printf("Word Counts:\n");
    print_word_counts(counts, num_counts);

    return 0;
}