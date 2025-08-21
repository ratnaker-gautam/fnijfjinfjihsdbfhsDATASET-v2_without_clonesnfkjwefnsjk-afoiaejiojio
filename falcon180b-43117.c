//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s.\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_SIZE];
    WordCount words[MAX_WORD_SIZE];
    int num_words = 0;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (num_words >= MAX_WORD_SIZE) {
                printf("Warning: Maximum number of words (%d) reached.\n", MAX_WORD_SIZE);
                break;
            }

            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}