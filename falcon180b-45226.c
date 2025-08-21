//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

void initWords(Word *words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }
}

int isSpam(char *text, Word *words) {
    int numSpamWords = 0;
    int totalWords = 0;
    int wordLen;
    char word[MAX_WORD_LEN];

    while ((wordLen = getWord(text, word)) > 0) {
        totalWords++;

        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                if (words[i].count >= 5) {
                    numSpamWords++;
                }
                break;
            }
        }

        if (i == MAX_WORDS) {
            strcpy(words[totalWords % MAX_WORDS].word, word);
            words[totalWords % MAX_WORDS].count = 1;
        }
    }

    if (totalWords <= 10 || numSpamWords <= 2) {
        return 0;
    } else {
        return 1;
    }
}

int getWord(char *text, char *word) {
    int len = 0;
    while (isalnum(*text)) {
        if (len >= MAX_WORD_LEN - 1) {
            break;
        }
        word[len++] = tolower(*text++);
    }
    word[len] = '\0';
    return len;
}

int main() {
    Word words[MAX_WORDS];
    initWords(words);

    char text[1000];
    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);

    int isSpamFlag = isSpam(text, words);

    if (isSpamFlag) {
        printf("The text is spam.\n");
    } else {
        printf("The text is not spam.\n");
    }

    return 0;
}