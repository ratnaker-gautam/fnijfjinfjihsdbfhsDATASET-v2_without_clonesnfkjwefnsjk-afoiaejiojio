//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_SIZE 100
#define MAX_LINE_SIZE 1000

struct word_count {
    char word[MAX_WORD_SIZE];
    int count;
};

void count_words(char *line, struct word_count *word_counts, int num_word_counts) {
    char *current_word = line;
    while (isspace(*current_word)) {
        current_word++;
    }
    int word_length = 0;
    while (!isspace(*current_word) && word_length < MAX_WORD_SIZE) {
        word_counts[num_word_counts].word[word_length] = *current_word;
        current_word++;
        word_length++;
    }
    word_counts[num_word_counts].word[word_length] = '\0';
    word_counts[num_word_counts].count = 1;
    count_words(current_word, word_counts, num_word_counts + 1);
}

int main() {
    FILE *file;
    char line[MAX_LINE_SIZE];
    struct word_count word_counts[100];
    int num_word_counts = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Cannot open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        count_words(line, word_counts, num_word_counts);
    }

    fclose(file);

    printf("Word\tCount\n");
    for (int i = 0; i < num_word_counts; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}