//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void add_word(char *line, WordCount *word_counts, int num_words) {
    char *word = strtok(line, " \t\n\r\f\v,.!?;:\"'");
    while (word!= NULL) {
        if (strlen(word) > 0) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                word_counts[num_words].word[0] = '\0';
                strcat(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }
        }
        word = strtok(NULL, " \t\n\r\f\v,.!?;:\"'");
    }
}

void print_word_counts(WordCount *word_counts, int num_words) {
    printf("Word\t\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t\t%d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount word_counts[100];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        add_word(line, word_counts, num_words);
    }

    fclose(file);

    print_word_counts(word_counts, num_words);

    return 0;
}