//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

typedef struct {
    char *word;
    int count;
} WordCount;

void add_word(WordCount *word_counts, int count, char *word) {
    WordCount *new_word_counts = realloc(word_counts, sizeof(WordCount) * (count + 1));
    if (new_word_counts == NULL) {
        printf("Error: Unable to allocate memory.\n");
        exit(1);
    }
    word_counts = new_word_counts;
    word_counts[count].word = word;
    word_counts[count].count = 1;
}

void print_word_counts(WordCount *word_counts, int count) {
    printf("Word Counts:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    char input_string[1000000];
    printf("Enter a string:\n");
    fgets(input_string, sizeof(input_string), stdin);
    input_string[strcspn(input_string, "\n")] = '\0';

    char *token = strtok(input_string, ",.!?;:\"'()[]{}<>");
    WordCount *word_counts = NULL;
    int count = 0;
    while (token!= NULL) {
        count++;
        add_word(word_counts, count, token);
        token = strtok(NULL, ",.!?;:\"'()[]{}<>");
    }

    print_word_counts(word_counts, count);

    for (int i = 0; i < count; i++) {
        free(word_counts[i].word);
    }
    free(word_counts);

    return 0;
}