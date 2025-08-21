//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_WORD_COUNT 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file '%s'\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORD_COUNT];
    int num_words = 0;
    int max_word_length = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *p = strtok(line, " \t\n\r\f\v,;.:?! ");
        while (p!= NULL) {
            int len = strlen(p);
            if (len > MAX_WORD_LENGTH) {
                printf("Error: Word '%s' exceeds maximum length of %d characters\n", p, MAX_WORD_LENGTH);
                return 1;
            }
            if (len > max_word_length) {
                max_word_length = len;
            }
            for (int i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, p) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (num_words >= MAX_WORD_COUNT) {
                printf("Error: Maximum word count of %d exceeded\n", MAX_WORD_COUNT);
                return 1;
            }
            WordCount *new_word = &words[num_words++];
            strcpy(new_word->word, p);
            new_word->count = 1;
            p = strtok(NULL, " \t\n\r\f\v,;.:?! ");
        }
    }

    fclose(file);

    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%-*s %d\n", max_word_length, words[i].word, words[i].count);
    }

    return 0;
}