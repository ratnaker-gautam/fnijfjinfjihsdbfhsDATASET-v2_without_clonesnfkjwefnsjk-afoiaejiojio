//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void read_words(char *filename, WordCount words[]) {
    FILE *file = fopen(filename, "r");
    char line[MAX_WORD_LENGTH];
    char *token;

    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (strlen(token) > 0) {
                int i;
                for (i = 0; i < MAX_WORDS && words[i].word[0]!= '\0'; i++) {
                    if (strcmp(token, words[i].word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == MAX_WORDS) {
                    printf("Too many words\n");
                    exit(1);
                }
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);

    qsort(words, MAX_WORDS, sizeof(WordCount), compare);
}

void print_words(WordCount words[]) {
    int i;

    for (i = 0; i < MAX_WORDS && words[i].word[0]!= '\0'; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    WordCount words[MAX_WORDS];

    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    read_words(argv[1], words);
    print_words(words);

    return 0;
}