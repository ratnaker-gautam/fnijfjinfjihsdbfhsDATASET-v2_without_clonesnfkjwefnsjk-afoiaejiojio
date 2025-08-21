//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE *file, WordCount *word_counts, int count) {
    char line[200];
    char word[MAX_WORD_LENGTH];
    int i, j;

    while (fgets(line, sizeof(line), file)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                if (isupper(line[i])) {
                    line[i] = tolower(line[i]);
                }
                strncat(word, &line[i], 1);
            } else if (word[0]!= '\0') {
                for (j = 0; j < count; j++) {
                    if (strcmp(word, word_counts[j].word) == 0) {
                        word_counts[j].count++;
                        break;
                    }
                }
                if (j == count) {
                    if (count >= MAX_WORD_COUNT) {
                        printf("Error: maximum word count exceeded\n");
                        exit(1);
                    }
                    strncpy(word_counts[count].word, word, MAX_WORD_LENGTH);
                    word_counts[count].count = 1;
                    count++;
                }
                word[0] = '\0';
            }
        }
    }
}

void print_word_counts(WordCount *word_counts, int count) {
    int i;

    for (i = 0; i < count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    WordCount word_counts[MAX_WORD_COUNT];
    int count = 0;

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        exit(1);
    }

    read_file(file, word_counts, count);

    fclose(file);
    print_word_counts(word_counts, count);

    return 0;
}