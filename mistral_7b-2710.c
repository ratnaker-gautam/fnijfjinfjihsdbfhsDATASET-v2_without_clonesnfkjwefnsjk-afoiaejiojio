//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLower(char *str) {
    int i;
    for (i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int main() {
    Word words[MAX_WORDS];
    int i, j, k, wordIndex = 0;
    char line[1000];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        toLower(line);
        i = 0;
        while (line[i] != '\0' && wordIndex < MAX_WORDS) {
            if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n') {
                j = i;
                while (line[j] != ' ' && line[j] != '\t' && line[j] != '\n') {
                    j++;
                }
                strncpy(words[wordIndex].word, &line[i], j - i);
                words[wordIndex].word[j - i] = '\0';
                words[wordIndex].count = 1;
                i = j;
                wordIndex++;
            } else {
                i++;
            }
        }

        for (i = 0; i < wordIndex; i++) {
            for (j = 0; j < wordIndex; j++) {
                if (strcmp(words[i].word, words[j].word) == 0) {
                    words[i].count += words[j].count;
                    free(words + j);
                    for (k = j; k < wordIndex; k++) {
                        words[k] = words[k + 1];
                    }
                    wordIndex--;
                    i--;
                    break;
                }
            }
        }
    }

    for (i = 0; i < wordIndex; i++) {
        printf("%s : %d\n", words[i].word, words[i].count);
    }

    return 0;
}