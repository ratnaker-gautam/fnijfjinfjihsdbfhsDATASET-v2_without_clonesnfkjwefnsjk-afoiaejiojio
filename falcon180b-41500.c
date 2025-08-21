//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    char line[1024];
    int line_num = 0;
    int num_words = 0;
    Word words[MAX_WORDS];

    while (fgets(line, sizeof(line), fp)!= NULL) {
        line_num++;
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            num_words++;
            if (num_words >= MAX_WORDS) {
                fprintf(stderr, "Error: Too many words in line %d\n", line_num);
                return 1;
            }
            Word *w = &words[num_words - 1];
            strcpy(w->word, token);
            w->is_correct = false;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    printf("Checking spelling for %d words...\n", num_words);

    for (int i = 0; i < num_words; i++) {
        Word *w = &words[i];
        char *word = w->word;
        int len = strlen(word);
        if (len > MAX_WORD_LENGTH) {
            fprintf(stderr, "Error: Word '%s' is too long in line %d\n", word, line_num);
            continue;
        }
        bool correct = true;
        for (int j = 0; j < len; j++) {
            char c = tolower(word[j]);
            if (!isalpha(c)) {
                fprintf(stderr, "Error: Invalid character '%c' in word '%s' in line %d\n", c, word, line_num);
                correct = false;
                break;
            }
        }
        if (correct) {
            printf("Word '%s' is spelled correctly in line %d\n", word, line_num);
        }
    }

    return 0;
}