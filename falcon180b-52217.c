//Falcon-180B DATASET v1.0 Category: Text processing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32

struct word_count {
    char word[MAX_WORD_LENGTH+1];
    int count;
};

void read_file(FILE *file, struct word_count *word_counts, int num_word_counts) {
    char line[MAX_LINE_LENGTH];
    char *word;
    int i;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            for (i = 0; i < num_word_counts; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_word_counts) {
                if (num_word_counts >= MAX_WORD_LENGTH) {
                    printf("Error: Too many unique words.\n");
                    exit(1);
                }
                strcpy(word_counts[num_word_counts].word, word);
                word_counts[num_word_counts].count = 1;
                num_word_counts++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void print_word_counts(struct word_count *word_counts, int num_word_counts) {
    int i;

    for (i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    struct word_count word_counts[MAX_WORD_LENGTH];
    int num_word_counts = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    read_file(file, word_counts, num_word_counts);
    print_word_counts(word_counts, num_word_counts);

    fclose(file);
    return 0;
}