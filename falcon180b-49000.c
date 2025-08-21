//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_WORD_COUNT 1024

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *input = fopen("input.txt", "r");
    if (input == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input)!= NULL) {
        int word_count = 0;
        WordCount words[MAX_WORD_COUNT];
        char *token = strtok(line, ",.?!;:\"'");
        while (token!= NULL) {
            if (word_count >= MAX_WORD_COUNT) {
                printf("Error: too many words in line.\n");
                return 1;
            }
            strcpy(words[word_count].word, token);
            words[word_count].count = 1;
            token = strtok(NULL, ",.?!;:\"'");
            word_count++;
        }
        for (int i = 0; i < word_count; i++) {
            for (int j = i + 1; j < word_count; j++) {
                if (strcmp(words[i].word, words[j].word) == 0) {
                    words[i].count += words[j].count;
                    words[j] = words[word_count - 1];
                    word_count--;
                    j--;
                }
            }
        }
        for (int i = 0; i < word_count; i++) {
            printf("%s %d\n", words[i].word, words[i].count);
        }
    }

    fclose(input);
    return 0;
}