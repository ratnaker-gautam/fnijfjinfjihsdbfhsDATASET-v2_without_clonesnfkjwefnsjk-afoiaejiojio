//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: random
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

Word words[MAX_WORDS];
int num_words = 0;

void toLowerCase(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        str[i] = tolower(str[i]);
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

int splitWord(char *line, int start) {
    int i = start;
    int len = 0;

    while (!isDelimiter(line[i]) && i < (strlen(line) - 1)) {
        if (len >= WORD_LENGTH - 1) {
            return -1;
        }
        toLowerCase(&line[i]);
        line[i + 1] = '\0';
        strcpy(words[num_words].word, &line[start]);
        num_words++;
        i++;
        len += i - start;
        start = i;
    }

    return i - start;
}

void printWord(Word word) {
    printf("%s : %d\n", word.word, word.count);
}

int main(int argc, char **argv) {
    FILE *fp;

    if (argc != 2) {
        printf("Usage : %s <filename>\n", argv[0]);
        return -1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file : %s\n", argv[1]);
        return -1;
    }

    char line[1024];
    int start = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        int len = splitWord(line, start);
        if (len < 0) {
            printf("Error splitting word\n");
            break;
        }
        start += len + 1;
    }

    for (int i = 0; i < num_words; i++) {
        for (int j = 0; j < num_words; j++) {
            if (strcmp(words[i].word, words[j].word) == 0) {
                words[i].count += words[j].count;
                num_words--;
                memmove(&words[j], &words[j + 1], sizeof(Word) * (num_words - j));
                break;
            }
        }
    }

    for (int i = 0; i < num_words; i++) {
        printWord(words[i]);
    }

    fclose(fp);
    return 0;
}