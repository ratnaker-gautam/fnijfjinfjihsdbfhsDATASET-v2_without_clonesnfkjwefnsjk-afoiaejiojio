//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LEN 50

typedef struct {
    char word[WORD_LEN];
    int count;
} WordStat;

void toLower(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int isSeparator(char c) {
    return (c == ' ' || c == '\t' || c == ',' || c == '.' || c == ':' || c == ';' || c == '!' || c == '?' || c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}');
}

void processWord(char *line, WordStat *stats) {
    char word[WORD_LEN];
    int i = 0;
    int length = 0;

    toLower(word);

    while (length < WORD_LEN && (i = getc(stdin)) != EOF && isalnum(i)) {
        word[length++] = i;
        word[length] = '\0';

        if (isspace(i)) {
            if (length > 0) {
                for (int j = 0; j < MAX_WORDS; j++) {
                    if (strcmp(stats[j].word, word) == 0) {
                        stats[j].count++;
                        break;
                    }
                }

                for (int j = 0; j < MAX_WORDS - 1; j++) {
                    if (stats[j + 1].count == 0) {
                        strcpy(stats[j].word, word);
                        stats[j].count = 1;
                        break;
                    }
                }
            }

            ungetc(i, stdin);
            break;
        } else {
            putc(i, stdout);
        }
    }
}

int main() {
    WordStat stats[MAX_WORDS];
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        stats[i].count = 0;
    }

    char line[1024];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        processWord(line, stats);
    }

    printf("\nWord count:\n");

    for (i = 0; i < MAX_WORDS && stats[i].count > 0; i++) {
        printf("%s : %d\n", stats[i].word, stats[i].count);
    }

    return 0;
}