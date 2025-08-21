//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void transform(char *str) {
    int i, j, len;
    char temp;

    len = strlen(str);
    for (i = 0, j = len - 1; i < len / 2; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }

    for (i = 0; str[i] != '\0'; i++) {
        if (isalpha(str[i])) {
            str[i] = toupper(str[i]);
        }
    }
}

int main() {
    int i, pos, index;
    char line[1024], word[WORD_LENGTH];
    Word words[MAX_WORDS];

    for (i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }

    while (fgets(line, sizeof(line), stdin) != NULL) {
        transform(line);
        pos = 0;
        index = 0;

        while (pos < strlen(line)) {
            if (isalpha(line[pos])) {
                do {
                    word[index++] = line[pos++];
                } while (isalnum(line[pos]));

                word[index] = '\0';
                index--;

                for (i = 0; i < MAX_WORDS; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }

                if (i == MAX_WORDS) {
                    for (i = 0; i < MAX_WORDS - 1; i++) {
                        if (strcmp(words[i].word, "") == 0) {
                            strcpy(words[i].word, word);
                            words[i].count = 1;
                            break;
                        }
                    }
                }
            } else {
                pos++;
            }
        }
    }

    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "") != 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}