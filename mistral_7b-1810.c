//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int count;
    char word[50];
} WordCount;

void CWordCountTool(char *inputText, WordCount words[]) {
    int i, length, wordLen;
    char *token;

    for (i = 0; i < 10; i++) {
        words[i].count = 0;
        strcpy(words[i].word, "");
    }

    token = strtok(inputText, " ,.-:;()[]{}\n\t\r\f\v");

    while (token != NULL) {
        length = strlen(token);
        for (i = 0; i < length; i++) {
            if (isalpha(token[i])) {
                wordLen = i;
                while (isalpha(token[wordLen])) {
                    wordLen++;
                }

                strncpy(words[(token[0] - 'a') % 10].word, &token[i], wordLen);
                words[(token[0] - 'a') % 10].count++;
                break;
            }
        }
        token = strtok(NULL, " ,.-:;()[]{}\n\t\r\f\v");
    }

    for (i = 0; i < 10; i++) {
        printf("\n%s : %d", words[i].word, words[i].count);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage : %s <text>\n", argv[0]);
        return 1;
    }

    WordCount words[10];

    CWordCountTool(argv[1], words);

    return 0;
}