//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void add_word(char *word, WordCount *word_counts, int count) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            return;
        }
    }
    strcpy(word_counts[count].word, word);
    word_counts[count].count = 1;
}

void print_word_counts(WordCount *word_counts, int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH];
    WordCount word_counts[1000];
    int count = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[0] = ch;
            int j = 1;
            while ((ch = fgetc(file))!= EOF && isalnum(ch)) {
                if (j >= MAX_WORD_LENGTH - 1) {
                    break;
                }
                word[j++] = ch;
            }
            word[j] = '\0';
            add_word(word, word_counts, count);
        }
    }

    fclose(file);

    print_word_counts(word_counts, count);

    return 0;
}