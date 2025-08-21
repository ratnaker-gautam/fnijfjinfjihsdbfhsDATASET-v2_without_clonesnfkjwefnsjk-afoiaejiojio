//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE *file, WordCount words[MAX_WORDS]) {
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v,.?!;:");
        while (token!= NULL) {
            int i;
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                    break;
                }
            }
            int word_length = strlen(token);
            if (word_length > MAX_WORD_LENGTH) {
                word_length = MAX_WORD_LENGTH;
            }
            strncpy(words[hash(token) % MAX_WORDS].word, token, word_length);
            words[hash(token) % MAX_WORDS].count++;
            token = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }
}

int hash(char *str) {
    int hash = 0;
    while (*str) {
        hash = *str + 31 * hash;
        str++;
    }
    return hash;
}

void print_results(WordCount words[MAX_WORDS]) {
    printf("Word\tCount\n");
    int total_count = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s\t%d\n", words[i].word, words[i].count);
            total_count += words[i].count;
        }
    }
    printf("\nTotal words: %d\n", total_count);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    WordCount words[MAX_WORDS];
    read_file(file, words);
    fclose(file);

    print_results(words);

    return 0;
}