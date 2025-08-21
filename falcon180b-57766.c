//Falcon-180B DATASET v1.0 Category: Text processing ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    int line_number = 0;
    int total_words = 0;
    struct word_count word_counts[MAX_WORDS];

    if (argc < 2) {
        printf("Please provide a filename as an argument.\n");
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        line_number++;
        total_words += count_words(line, word_counts);
    }

    fclose(file);

    printf("Total words: %d\n", total_words);
    print_word_counts(word_counts, total_words);

    return 0;
}

int count_words(char *line, struct word_count *word_counts) {
    char *word = strtok(line, ",.?!;:");
    int count = 0;

    while (word!= NULL) {
        if (count >= MAX_WORDS) {
            printf("Reached maximum number of words.\n");
            break;
        }

        strcpy(word_counts[count].word, word);
        word_counts[count].count++;
        count++;

        word = strtok(NULL, ",.?!;:");
    }

    return count;
}

void print_word_counts(struct word_count *word_counts, int total_words) {
    printf("Word counts:\n");
    for (int i = 0; i < total_words; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}