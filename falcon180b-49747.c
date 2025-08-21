//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_SIZE 100
#define MAX_LINE_SIZE 1000

struct word_count {
    char word[MAX_WORD_SIZE];
    int count;
};

void add_word(struct word_count *word_counts, int count, char *word) {
    int i;
    for (i = 0; i < count; i++) {
        strcpy(word_counts[i].word, word);
        word_counts[i].count++;
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];
    struct word_count word_counts[1000];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f");
        while (token!= NULL) {
            strcpy(word, token);
            token = strtok(NULL, " \t\n\r\f");
            add_word(word_counts, num_words, word);
        }
        num_words++;
    }

    fclose(file);

    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}