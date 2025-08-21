//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: beginner-friendly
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

void read_file(FILE* fp, char* buffer, int buffer_size) {
    int ch;
    int index = 0;

    while ((ch = fgetc(fp))!= EOF) {
        if (index < buffer_size - 1) {
            buffer[index++] = ch;
        }
    }

    buffer[index] = '\0';
}

void tokenize(char* buffer, WordCount* word_counts, int num_word_counts) {
    char* word = strtok(buffer, ",.?!;:");

    while (word!= NULL && num_word_counts > 0) {
        int i;
        for (i = 0; i < num_word_counts; i++) {
            if (strcmp(word, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }

        if (i == num_word_counts) {
            if (num_word_counts < MAX_WORDS) {
                strcpy(word_counts[num_word_counts].word, word);
                word_counts[num_word_counts].count = 1;
                num_word_counts++;
            }
        }

        word = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount* word_counts, int num_word_counts) {
    int i;

    for (i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char* argv[]) {
    FILE* fp;
    char buffer[1024];
    WordCount word_counts[MAX_WORDS];
    int num_word_counts = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");

    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    read_file(fp, buffer, sizeof(buffer));
    fclose(fp);

    tokenize(buffer, word_counts, num_word_counts);
    print_word_counts(word_counts, num_word_counts);

    return 0;
}