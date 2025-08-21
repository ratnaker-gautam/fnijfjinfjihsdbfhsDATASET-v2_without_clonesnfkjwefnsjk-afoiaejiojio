//Falcon-180B DATASET v1.0 Category: Text processing ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_LENGTH_MAX 100

typedef struct {
    char word[WORD_LENGTH_MAX];
    int count;
} WordCount;

void add_word(char* line, WordCount* word_counts, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(line, word_counts[i].word) == 0) {
            word_counts[i].count++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Error: maximum number of words exceeded\n");
        exit(1);
    }
    strcpy(word_counts[num_words].word, line);
    word_counts[num_words].count = 1;
    num_words++;
}

void print_word_counts(WordCount* word_counts, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE* file;
    char line[WORD_LENGTH_MAX];
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: unable to open input file\n");
        exit(1);
    }

    while (fgets(line, WORD_LENGTH_MAX, file)!= NULL) {
        int len = strlen(line);
        if (len > 0 && line[len-1] == '\n') {
            line[len-1] = '\0';
        }
        add_word(line, word_counts, num_words);
    }

    fclose(file);

    print_word_counts(word_counts, num_words);

    return 0;
}