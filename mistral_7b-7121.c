//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 10000
#define WORD_LEN 50

typedef struct Word {
    char str[WORD_LEN];
    int count;
} Word;

void str_trim(char *str) {
    int i = 0, j = 0;
    while (str[i] != '\0' && (str[i] == ' ' || str[i] == '\t')) i++;
    j = i;
    while (str[++i] != '\0') {}
    memmove(str, str + i - j, j - i + 1);
}

int main() {
    Word words[MAX_WORDS];
    int num_words = 0;
    char line[1024];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *token = strtok(line, " .,\n\t");
        while (token != NULL) {
            for (int i = 0; i < num_words; i++) {
                if (strcmp(words[i].str, token) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (num_words < MAX_WORDS) {
                str_trim(token);
                strcpy(words[num_words].str, token);
                words[num_words].count = 1;
                num_words++;
            } else {
                printf("Too many words!\n");
                return 1;
            }
        }
        token = NULL;
    }

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].str, words[i].count);
    }

    return 0;
}