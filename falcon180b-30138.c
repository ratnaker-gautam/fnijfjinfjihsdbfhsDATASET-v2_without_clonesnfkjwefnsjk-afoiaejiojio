//Falcon-180B DATASET v1.0 Category: File handling ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

bool is_alpha(char c) {
    return isalpha(c);
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_LINE_LENGTH];
    char delim[] = " \t\n\r\f\v";
    WordCount words[MAX_NUM_WORDS];
    int num_words = 0;
    int i;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *token = strtok(line, delim);

        while (token!= NULL) {
            if (num_words >= MAX_NUM_WORDS) {
                printf("Error: Too many words.\n");
                exit(1);
            }

            int len = strlen(token);

            if (len > MAX_LINE_LENGTH) {
                printf("Error: Word is too long.\n");
                exit(1);
            }

            strcpy(words[num_words].word, token);
            words[num_words].count = 1;

            num_words++;

            token = strtok(NULL, delim);
        }
    }

    fclose(file);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}