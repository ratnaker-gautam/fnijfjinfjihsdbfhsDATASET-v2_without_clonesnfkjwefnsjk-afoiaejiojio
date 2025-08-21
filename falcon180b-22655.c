//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

void read_file(FILE *file, struct word_count *word_counts, int *num_words) {
    char line[1024];
    char *word;
    while (fgets(line, sizeof(line), file)!= NULL) {
        word = line;
        while ((word = strtok(word, " \t\n\r\f\v.,!?;:\"'"))!= NULL) {
            int i;
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                    break;
                }
            }
            int word_index = -1;
            for (i = 0; i < *num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_index = i;
                    break;
                }
            }
            if (word_index == -1) {
                if (*num_words >= MAX_WORDS) {
                    printf("Error: Maximum number of words exceeded.\n");
                    exit(1);
                }
                strcpy(word_counts[*num_words].word, word);
                (*num_words)++;
            }
            word_counts[word_index].count++;
        }
    }
}

void write_word_counts(struct word_count *word_counts, int num_words) {
    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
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
    int num_words = 0;
    struct word_count word_counts[MAX_WORDS];
    read_file(file, word_counts, &num_words);
    fclose(file);
    write_word_counts(word_counts, num_words);
    return 0;
}