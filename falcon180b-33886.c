//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE *file, WordCount *word_counts) {
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i, j;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        i = 0;
        while (i < strlen(line)) {
            if (isalpha(line[i])) {
                j = 0;
                while (isalpha(line[i]) && j < MAX_WORD_LENGTH - 1) {
                    word[j++] = tolower(line[i++]);
                }
                word[j] = '\0';
                for (i = 0; i < MAX_WORD_LENGTH; i++) {
                    if (word_counts[i].word[0] == '\0') {
                        strcpy(word_counts[i].word, word);
                        word_counts[i].count = 1;
                        break;
                    }
                }
            }
            i++;
        }
    }
}

void print_word_counts(WordCount *word_counts) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word[0]!= '\0') {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    WordCount word_counts[MAX_WORDS];

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    read_file(file, word_counts);

    fclose(file);

    print_word_counts(word_counts);

    return 0;
}