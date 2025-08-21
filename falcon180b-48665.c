//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char *word;
    int count;
} WordCount;

void read_file(FILE *file, WordCount *word_counts, int num_word_counts) {
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    char *token;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            strncpy(word, token, MAX_WORD_LENGTH);
            word[MAX_WORD_LENGTH - 1] = '\0';

            int i;
            for (i = 0; i < num_word_counts; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }

            if (i == num_word_counts) {
                WordCount new_word_count;
                strncpy(new_word_count.word, word, MAX_WORD_LENGTH);
                new_word_count.word[MAX_WORD_LENGTH - 1] = '\0';
                new_word_count.count = 1;

                word_counts = realloc(word_counts, sizeof(WordCount) * (num_word_counts + 1));
                word_counts[num_word_counts] = new_word_count;
                num_word_counts++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }
}

void print_word_counts(WordCount *word_counts, int num_word_counts) {
    for (int i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    int num_word_counts = 0;
    WordCount *word_counts = NULL;

    read_file(file, word_counts, num_word_counts);

    print_word_counts(word_counts, num_word_counts);

    free(word_counts);
    fclose(file);

    return 0;
}