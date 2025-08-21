//Falcon-180B DATASET v1.0 Category: Text processing ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void process_line(char* line, WordCount* word_counts) {
    char* word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
        }
        int j;
        for (j = 0; j < MAX_WORDS; j++) {
            if (strcmp(word_counts[j].word, word) == 0) {
                word_counts[j].count++;
                break;
            }
        }
        if (j == MAX_WORDS) {
            strcpy(word_counts[j].word, word);
            word_counts[j].count = 1;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount* word_counts) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    char line[MAX_WORD_LENGTH];
    WordCount word_counts[MAX_WORDS];
    memset(word_counts, 0, sizeof(WordCount) * MAX_WORDS);

    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        process_line(line, word_counts);
    }

    fclose(file);

    print_word_counts(word_counts);

    return 0;
}