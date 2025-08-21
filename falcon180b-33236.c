//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void read_file(char *filename, WordCount *word_counts) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    char word[MAX_WORD_LEN];
    while (fscanf(file, "%s", word)!= EOF) {
        int len = strlen(word);
        if (len >= MAX_WORD_LEN) {
            printf("Warning: word \"%s\" is too long, truncating\n", word);
            len = MAX_WORD_LEN - 1;
        }
        word[len] = '\0';
        for (int i = 0; i < len; i++) {
            word[i] = tolower(word[i]);
        }
        int index = hash(word);
        word_counts[index].count++;
    }

    fclose(file);
}

int hash(char *word) {
    int hash = 0;
    for (int i = 0; i < strlen(word); i++) {
        hash = (hash * 31) ^ tolower(word[i]);
    }
    return hash % MAX_WORDS;
}

void print_word_counts(WordCount *word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    char filename[100];
    printf("Enter filename: ");
    scanf("%s", filename);

    WordCount word_counts[MAX_WORDS];
    memset(word_counts, 0, sizeof(word_counts));

    read_file(filename, word_counts);

    printf("Word counts:\n");
    print_word_counts(word_counts);

    return 0;
}