//Falcon-180B DATASET v1.0 Category: Text processing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE *file, char *buffer, int max_length) {
    int ch;
    int index = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (index >= max_length - 1) {
            printf("Error: Buffer overflow\n");
            exit(1);
        }
        buffer[index++] = ch;
    }
    buffer[index] = '\0';
}

int is_word(char c) {
    return isalpha(c);
}

void tokenize(char *sentence, WordCount words[], int max_words) {
    char *token = strtok(sentence, ",.?!;:");
    int word_count = 0;

    while (token!= NULL && word_count < max_words) {
        if (strlen(token) > MAX_WORD_LENGTH) {
            printf("Error: Word too long\n");
            exit(1);
        }
        strcpy(words[word_count].word, token);
        words[word_count].count = 1;
        word_count++;
        token = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount words[], int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *file;
    char buffer[MAX_SENTENCE_LENGTH];
    WordCount words[MAX_WORD_LENGTH];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        exit(1);
    }

    while (fgets(buffer, MAX_SENTENCE_LENGTH, file)!= NULL) {
        num_words = 0;
        read_file(file, buffer, MAX_SENTENCE_LENGTH);
        tokenize(buffer, words, MAX_WORD_LENGTH);
        print_word_counts(words, num_words);
    }

    fclose(file);
    return 0;
}