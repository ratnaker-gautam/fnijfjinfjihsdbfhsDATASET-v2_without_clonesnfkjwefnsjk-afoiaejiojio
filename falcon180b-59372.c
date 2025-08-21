//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char *word;
    int length;
    int count;
} Word;

void read_file(FILE *file, char *line, int max_length);
void tokenize_line(char *line, Word *words, int max_words);
void print_word_counts(Word *words, int num_words);

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Word words[MAX_NUM_WORDS];
    int num_words = 0;

    file = fopen("resume.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (num_words >= MAX_NUM_WORDS) {
            printf("Maximum number of words reached.\n");
            break;
        }

        tokenize_line(line, words, MAX_NUM_WORDS);
        num_words += 1;
    }

    print_word_counts(words, num_words);

    fclose(file);

    return 0;
}

void read_file(FILE *file, char *line, int max_length) {
    int c;
    int length = 0;

    while ((c = fgetc(file))!= EOF && length < max_length) {
        if (isspace(c)) {
            line[length] = '\0';
            break;
        }

        line[length] = c;
        length += 1;
    }

    line[length] = '\0';
}

void tokenize_line(char *line, Word *words, int max_words) {
    int i = 0;
    char *word = strtok(line, " ");

    while (word!= NULL && i < max_words) {
        words[i].word = word;
        words[i].length = strlen(word);
        words[i].count = 1;

        i += 1;
        word = strtok(NULL, " ");
    }
}

void print_word_counts(Word *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}