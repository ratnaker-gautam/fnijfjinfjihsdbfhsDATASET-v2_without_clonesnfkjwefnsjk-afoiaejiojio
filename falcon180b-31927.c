//Falcon-180B DATASET v1.0 Category: Text processing ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE *file, char *line, int max_length) {
    char c;
    int i = 0;
    while ((c = fgetc(file))!= EOF) {
        if (i == max_length - 1) {
            line[i] = '\0';
            break;
        }
        line[i++] = c;
    }
}

void tokenize(char *line, WordCount *word_counts, int num_words) {
    char *token;
    int i = 0;
    while ((token = strtok(line, " \t\r\n\f\v"))!= NULL) {
        if (i == num_words - 1) {
            break;
        }
        strcpy(word_counts[i].word, token);
        word_counts[i].count = 1;
        i++;
    }
}

void print_word_counts(WordCount *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount word_counts[MAX_NUM_WORDS];
    int num_words = 0;

    file = fopen("love_letter.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        read_file(file, line, MAX_LINE_LENGTH);
        tokenize(line, word_counts, MAX_NUM_WORDS);
        num_words = MAX_NUM_WORDS;
    }

    print_word_counts(word_counts, num_words);

    fclose(file);
    return 0;
}