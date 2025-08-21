//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    WordCount words[MAX_NUM_WORDS];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int i = 0;
        token = strtok(line, ",.!?;:\"'");

        while (token!= NULL) {
            if (num_words >= MAX_NUM_WORDS) {
                printf("Error: too many words in line\n");
                exit(1);
            }

            words[num_words].word = strdup(token);
            words[num_words].count = 1;
            num_words++;

            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    printf("Word Count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}