//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 10000

typedef struct Word {
    char *word;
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

int isSameWord(char *str1, char *str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);

    if (len1 != len2)
        return 0;

    for (int i = 0; i < len1; i++) {
        if (str1[i] != str2[i])
            return 0;
    }

    return 1;
}

int main() {
    char line[MAX_LINE_LENGTH];
    int inWord = 0;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        toLowerCase(line);
        char *token = strtok(line, " ,.!?:;\"'()[]{}<>") ;
        if (token != NULL) {
            if (!inWord) {
                num_words++;
                words[num_words - 1].word = (char *)malloc(strlen(token) + 1);
                strcpy(words[num_words - 1].word, token);
                words[num_words - 1].count = 1;
                inWord = 1;
            } else if (isSameWord(words[num_words - 1].word, token)) {
                words[num_words - 1].count++;
            } else {
                num_words++;
                words[num_words - 1].word = (char *)malloc(strlen(token) + 1);
                strcpy(words[num_words - 1].word, token);
                words[num_words - 1].count = 1;
                inWord = 1;
            }
        } else {
            inWord = 0;
        }
    }

    for (int i = 0; i < num_words; i++) {
        printf("%s : %d\n", words[i].word, words[i].count);
        free(words[i].word);
    }

    return 0;
}