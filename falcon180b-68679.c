//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define WORD_SIZE 32

typedef struct {
    char word[WORD_SIZE];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char line[MAX_WORDS * WORD_SIZE];
    char *tokens[MAX_WORDS];
    int num_tokens = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            if (num_tokens >= MAX_WORDS) {
                printf("Too many words in line: %s\n", line);
                break;
            }
            tokens[num_tokens++] = word;
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);

    WordCount words[MAX_WORDS];
    memset(words, 0, sizeof(words));

    for (int i = 0; i < num_tokens; i++) {
        WordCount *word_count = &words[hash_string(tokens[i]) % MAX_WORDS];
        word_count->count++;
    }

    printf("Word count:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}

// Hash function
int hash_string(char *str) {
    int hash = 0;
    while (*str) {
        hash = (*str + 31 * hash) % WORD_SIZE;
        str++;
    }
    return hash;
}