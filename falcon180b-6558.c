//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    WordCount words[MAX_NUM_WORDS];
    int num_words = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 2;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        num_words = 0;
        token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL && num_words < MAX_NUM_WORDS) {
            for (i = 0; i < strlen(token); i++) {
                if (!isalnum(token[i])) {
                    token[i] = '\0';
                }
            }
            strcpy(words[num_words].word, token);
            words[num_words].count++;
            num_words++;
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}