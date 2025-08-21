//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 20
#define MAX_LINE_LEN 1000
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void read_file(FILE *file, char *line) {
    char c;
    int len = 0;

    while ((c = fgetc(file))!= EOF) {
        line[len++] = tolower(c);

        if (len == MAX_LINE_LEN) {
            // Line is too long, ignore the rest of the line
            break;
        }
    }

    line[len] = '\0';
}

void parse_words(char *line, WordCount *word_counts, int num_word_counts) {
    char *word = strtok(line, ",.!?;:\"'`-");

    while (word!= NULL) {
        int i;

        for (i = 0; i < num_word_counts; i++) {
            if (strcmp(word, word_counts[i].word) == 0) {
                // Word already exists, increment count
                word_counts[i].count++;
                break;
            }
        }

        // Word not found, add new word
        if (i == num_word_counts) {
            strncpy(word_counts[num_word_counts].word, word, MAX_WORD_LEN);
            word_counts[num_word_counts].count = 1;
            num_word_counts++;
        }

        word = strtok(NULL, ",.!?;:\"'`-");
    }
}

void print_word_counts(WordCount *word_counts, int num_word_counts) {
    int i;

    for (i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LEN];
    WordCount word_counts[MAX_NUM_WORDS];
    int num_word_counts = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        parse_words(line, word_counts, num_word_counts);
    }

    fclose(file);

    print_word_counts(word_counts, num_word_counts);

    return 0;
}