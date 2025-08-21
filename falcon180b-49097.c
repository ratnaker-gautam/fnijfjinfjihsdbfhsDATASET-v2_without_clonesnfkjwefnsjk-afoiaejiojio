//Falcon-180B DATASET v1.0 Category: Text processing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_SIZE 100
#define MAX_LINE_SIZE 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

void process_line(char *line, WordCount words[]) {
    char *token = strtok(line, ",.?!;:");
    while (token!= NULL) {
        int i;
        for (i = 0; i < sizeof(words) / sizeof(WordCount); i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == sizeof(words) / sizeof(WordCount)) {
            strcpy(words[i].word, token);
            words[i].count = 1;
        }
        token = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount words[], int num_words) {
    printf("Word Counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_SIZE];
    WordCount words[10]; // Initialize with 10 words

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    int num_words = 0;
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        process_line(line, words);
        num_words++;
    }

    fclose(file);

    print_word_counts(words, num_words);

    return 0;
}