//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: all-encompassing
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

void add_word(WordCount *word_counts, int count, char *word) {
    int i;
    for (i = 0; i < count - 1; i++) {
        word_counts[i].count++;
    }
    word_counts[count - 1].word = word;
}

void print_word_counts(WordCount *word_counts, int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char line[1024];
    char *token;
    WordCount word_counts[MAX_WORDS];
    int count = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.!?;:\"'");
        while (token!= NULL) {
            int word_length = strlen(token);
            if (word_length > 0 && isalpha(token[0])) {
                add_word(word_counts, count, token);
            }
            token = strtok(NULL, ",.!?;:\"'");
        }
        count++;
    }

    print_word_counts(word_counts, count);

    fclose(file);

    return 0;
}