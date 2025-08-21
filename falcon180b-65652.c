//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 32

typedef struct {
    char *word;
    int count;
} WordCount;

void read_file(FILE *file, char *text) {
    char ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (i >= MAX_LINE_LENGTH - 1) {
            text[i] = '\0';
            break;
        }
        if (isalpha(ch)) {
            text[i++] = tolower(ch);
        }
    }
    text[i] = '\0';
}

void count_words(char *text, WordCount *word_counts, int num_words) {
    char *word;
    int i = 0;
    while ((word = strtok(text, " "))!= NULL) {
        if (i >= num_words) {
            break;
        }
        word_counts[i].word = word;
        word_counts[i].count = 0;
        i++;
    }
}

void display_word_counts(WordCount *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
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
        printf("Error opening file.\n");
        return 1;
    }

    char text[MAX_LINE_LENGTH];
    read_file(file, text);

    int num_words = 10;
    WordCount word_counts[num_words];
    count_words(text, word_counts, num_words);

    display_word_counts(word_counts, num_words);

    fclose(file);
    return 0;
}