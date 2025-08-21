//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_SIZE 50

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} Word;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_SIZE];
    int i, j, k, n, len;
    Word words[MAX_WORDS];
    int num_words = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        len = strlen(line);
        for (i = 0; i < len; i++) {
            if (isspace(line[i])) {
                line[i] = '\0';
            }
        }
        n = 0;
        while (n < num_words && strcmp(words[n].word, line)!= 0) {
            n++;
        }
        if (n == num_words) {
            if (num_words >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                fclose(file);
                return 1;
            }
            strcpy(words[num_words].word, line);
            words[num_words].count = 1;
            num_words++;
        } else {
            words[n].count++;
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}