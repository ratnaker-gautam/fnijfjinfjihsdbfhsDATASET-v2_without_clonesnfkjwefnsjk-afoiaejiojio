//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Alan Turing
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void read_file(FILE *file, char *text) {
    char ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        text[i++] = ch;
    }
    text[i] = '\0';
}

int is_word(char ch) {
    return isalnum(ch) || ch == '.' || ch == ',' || ch == '!' || ch == '?';
}

void tokenize(char *text, WordCount *word_counts, int num_words) {
    char *token = strtok(text, ",.?!;:");
    int i = 0;

    while (token!= NULL && i < num_words) {
        if (strlen(token) > 0) {
            strcpy(word_counts[i].word, token);
            word_counts[i].count = 1;
            i++;
        }
        token = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    FILE *file;
    char text[MAX_WORDS * MAX_WORD_LEN];
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;

    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    read_file(file, text);
    fclose(file);

    tokenize(text, word_counts, MAX_WORDS);
    print_word_counts(word_counts, num_words);

    return 0;
}