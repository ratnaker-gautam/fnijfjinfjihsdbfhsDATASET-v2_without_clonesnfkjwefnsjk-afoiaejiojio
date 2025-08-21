//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    WordCount words[MAX_LINE_LENGTH];
    int num_words = 0;
    int line_num = 1;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int i = 0;
        while (isspace(line[i])) {
            i++;
        }
        if (line[i] == '\0') {
            continue;
        }

        char *word = line + i;
        while (!isspace(word[0])) {
            word++;
        }
        int word_len = word - line - i;

        if (word_len > MAX_WORD_LENGTH) {
            printf("Error: Word too long on line %d.\n", line_num);
            return 1;
        }

        for (int j = 0; j < num_words; j++) {
            if (strcmp(words[j].word, line + i) == 0) {
                words[j].count++;
                break;
            }
        }

        if (num_words >= MAX_LINE_LENGTH) {
            printf("Error: Too many words on line %d.\n", line_num);
            return 1;
        }

        words[num_words].word[0] = '\0';
        strncat(words[num_words].word, line + i, MAX_WORD_LENGTH - 1);
        words[num_words].count = 1;
        num_words++;

        line_num++;
    }

    fclose(file);

    printf("Line\tWord\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%d\t%s\t%d\n", i + 1, words[i].word, words[i].count);
    }

    return 0;
}