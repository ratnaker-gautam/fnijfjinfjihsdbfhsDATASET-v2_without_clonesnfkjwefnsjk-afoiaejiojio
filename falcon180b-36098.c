//Falcon-180B DATASET v1.0 Category: File handling ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void ReadFile(FILE* file, char* line, int max_length) {
    int ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF && i < max_length - 1) {
        if (isalpha(ch)) {
            line[i++] = tolower(ch);
        }
    }

    line[i] = '\0';
}

void CountWords(char* line, WordCount* word_counts, int num_words) {
    char* word;
    int i, j;

    word = strtok(line, " \t\r\n");

    while (word!= NULL && num_words > 0) {
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
        }

        for (j = 0; j < num_words; j++) {
            if (strcmp(word, word_counts[j].word) == 0) {
                word_counts[j].count++;
                break;
            }
        }

        if (j == num_words) {
            if (num_words >= MAX_WORD_LENGTH) {
                printf("Error: Too many unique words.\n");
                exit(1);
            }

            strcpy(word_counts[num_words].word, word);
            word_counts[num_words].count = 1;
            num_words++;
        }

        word = strtok(NULL, " \t\r\n");
    }
}

void PrintWordCounts(WordCount* word_counts, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE* file;
    char line[MAX_LINE_LENGTH];
    WordCount word_counts[MAX_WORD_LENGTH];
    int num_words = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        ReadFile(file, line, MAX_LINE_LENGTH);
        CountWords(line, word_counts, num_words);
    }

    PrintWordCounts(word_counts, num_words);

    fclose(file);

    return 0;
}