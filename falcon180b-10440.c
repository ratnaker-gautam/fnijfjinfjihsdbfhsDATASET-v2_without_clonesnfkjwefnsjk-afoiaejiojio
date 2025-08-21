//Falcon-180B DATASET v1.0 Category: Text processing ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1000

typedef struct {
    char *word;
    int count;
} WordCount;

void read_file(FILE *file, char *text) {
    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        strcat(text, line);
        strcat(text, "\n");
    }
}

void count_words(char *text, WordCount *word_counts, int num_words) {
    char *token;
    char *saveptr = NULL;
    int i = 0;

    token = strtok_r(text, " ", &saveptr);
    while (token!= NULL && i < num_words) {
        word_counts[i].word = token;
        word_counts[i].count = 1;
        i++;
        token = strtok_r(NULL, " ", &saveptr);
    }
}

void print_word_counts(WordCount *word_counts, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char text[MAX_LINE_SIZE * 100]; // assuming max file size of 100KB
    WordCount word_counts[10];
    int num_words = 0;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    read_file(file, text);
    fclose(file);

    count_words(text, word_counts, num_words);
    print_word_counts(word_counts, num_words);

    return 0;
}