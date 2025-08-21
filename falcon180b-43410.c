//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int freq;
} WordFreq;

void initWords(WordFreq words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].freq = 0;
        strcpy(words[i].word, "");
    }
}

int isWord(char c) {
    if (isalpha(c)) {
        return 1;
    }
    return 0;
}

int getWord(char sentence[], char word[]) {
    int len = 0;
    char c;
    while (1) {
        c = sentence[len];
        if (isWord(c)) {
            strncat(word, &c, 1);
            len++;
        } else {
            word[len] = '\0';
            return len;
        }
    }
}

int main() {
    FILE *fp;
    char sentence[1000];
    WordFreq words[MAX_WORDS];
    initWords(words);
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }
    while (fgets(sentence, sizeof(sentence), fp)!= NULL) {
        int len;
        char word[MAX_WORD_LEN];
        char *p;
        len = strlen(sentence);
        for (int i = 0; i < len; i++) {
            if (isWord(sentence[i])) {
                p = &sentence[i];
                while (isWord(p[0])) {
                    p++;
                }
                len = p - sentence;
                strncpy(word, sentence, len);
                word[len] = '\0';
                if (strlen(word) > 0) {
                    for (int j = 0; j < MAX_WORDS; j++) {
                        if (strcmp(word, words[j].word) == 0) {
                            words[j].freq++;
                            break;
                        }
                    }
                }
            }
        }
    }
    fclose(fp);
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].freq > 0) {
            printf("%s: %d\n", words[i].word, words[i].freq);
        }
    }
    return 0;
}