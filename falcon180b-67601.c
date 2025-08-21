//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char *word;
    int count;
} WordCount;

void word_count(FILE *file, WordCount *word_counts, int num_words) {
    char line[MAX_LINE_LENGTH];
    char *token;
    int i;

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.!?;:\n");
        while (token!= NULL) {
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                if (num_words >= MAX_WORD_LENGTH) {
                    printf("Error: too many words\n");
                    exit(1);
                }

                strncpy(word_counts[num_words].word, token, MAX_WORD_LENGTH - 1);
                word_counts[num_words].word[MAX_WORD_LENGTH - 1] = '\0';
                word_counts[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, ",.!?;:\n");
        }
    }
}

void print_word_counts(WordCount *word_counts, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    WordCount word_counts[MAX_WORD_LENGTH];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: could not open file\n");
        return 1;
    }

    word_count(file, word_counts, num_words);

    fclose(file);

    print_word_counts(word_counts, num_words);

    return 0;
}