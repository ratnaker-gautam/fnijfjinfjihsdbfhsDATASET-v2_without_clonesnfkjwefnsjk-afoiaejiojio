//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 50
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

void read_file(FILE *file, char *buffer) {
    int ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (i >= MAX_LINE_SIZE) {
            printf("Error: Line is too long.\n");
            exit(1);
        }
        buffer[i++] = ch;
    }
    buffer[i] = '\0';
}

void tokenize(char *line, char **tokens) {
    int i = 0;
    char *token;

    tokens[i++] = strtok(line, ",.!?;:\"'()[]{}<>");

    while ((token = strtok(NULL, ",.!?;:\"'()[]{}<>"))!= NULL) {
        if (i >= MAX_WORD_COUNT) {
            printf("Error: Too many words.\n");
            exit(1);
        }
        strcpy(tokens[i++], token);
    }
}

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_word_counts(WordCount *word_counts, int count) {
    qsort(word_counts, count, sizeof(WordCount), compare_words);

    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[MAX_LINE_SIZE];
    char *tokens[MAX_WORD_COUNT];

    WordCount word_counts[MAX_WORD_COUNT];
    int word_count = 0;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        tokenize(line, tokens);

        for (int i = 0; i < MAX_WORD_COUNT && tokens[i]!= NULL; i++) {
            WordCount *word = NULL;

            for (int j = 0; j < word_count; j++) {
                if (strcmp(tokens[i], word_counts[j].word) == 0) {
                    word_counts[j].count++;
                    word = &word_counts[j];
                    break;
                }
            }

            if (word == NULL) {
                if (word_count >= MAX_WORD_COUNT) {
                    printf("Error: Too many unique words.\n");
                    exit(1);
                }
                strcpy(word_counts[word_count].word, tokens[i]);
                word_counts[word_count].count = 1;
                word = &word_counts[word_count];
                word_count++;
            }
        }
    }

    print_word_counts(word_counts, word_count);

    fclose(file);
    return 0;
}