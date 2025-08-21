//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize_word_counts(WordCount counts[], int num_counts) {
    for (int i = 0; i < num_counts; i++) {
        counts[i].count = 0;
        strcpy(counts[i].word, "");
    }
}

void update_word_counts(WordCount counts[], int num_counts, const char* word) {
    int word_length = strlen(word);
    if (word_length > MAX_WORD_LENGTH) {
        printf("Error: Word '%s' is too long.\n", word);
        exit(1);
    }
    for (int i = 0; i < num_counts; i++) {
        if (strcmp(counts[i].word, word) == 0) {
            counts[i].count++;
            break;
        }
    }
    if (strcmp(counts[num_counts-1].word, "") == 0) {
        strcpy(counts[num_counts-1].word, word);
        counts[num_counts-1].count++;
    } else {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
}

void print_word_counts(WordCount counts[], int num_counts) {
    printf("Word\tCount\n");
    for (int i = 0; i < num_counts; i++) {
        if (counts[i].count > 0) {
            printf("%s\t%d\n", counts[i].word, counts[i].count);
        }
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    WordCount counts[100];
    int num_counts = 0;
    initialize_word_counts(counts, 100);

    printf("Enter text:\n");
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        char* word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            update_word_counts(counts, num_counts, word);
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    print_word_counts(counts, num_counts);

    return 0;
}